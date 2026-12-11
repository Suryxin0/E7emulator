"""Record Lua error markers emitted to Windows user-mode debug output."""

import argparse
import ctypes as ct
import json
import re
import time
from contextlib import ExitStack
from ctypes import wintypes as win
from datetime import datetime, timezone
from pathlib import Path, PureWindowsPath


kernel = ct.WinDLL("kernel32", use_last_error=True)


def bind(name, result, *arguments):
    call = getattr(kernel, name)
    call.restype = result
    call.argtypes = arguments
    return call


create_event = bind("CreateEventW", win.HANDLE, win.LPVOID, win.BOOL, win.BOOL, win.LPCWSTR)
create_mapping = bind("CreateFileMappingW", win.HANDLE, win.HANDLE, win.LPVOID,
                      win.DWORD, win.DWORD, win.DWORD, win.LPCWSTR)
map_view = bind("MapViewOfFile", win.LPVOID, win.HANDLE, win.DWORD, win.DWORD, win.DWORD, ct.c_size_t)
unmap_view = bind("UnmapViewOfFile", win.BOOL, win.LPCVOID)
close_handle = bind("CloseHandle", win.BOOL, win.HANDLE)
set_event = bind("SetEvent", win.BOOL, win.HANDLE)
wait_one = bind("WaitForSingleObject", win.DWORD, win.HANDLE, win.DWORD)
open_process = bind("OpenProcess", win.HANDLE, win.DWORD, win.BOOL, win.DWORD)
query_image = bind("QueryFullProcessImageNameW", win.BOOL, win.HANDLE, win.DWORD,
                   win.LPWSTR, ct.POINTER(win.DWORD))

MARKER = re.compile(r"\b(G_TRACKBACK|Lua error|stack traceback)\b", re.IGNORECASE)
LUA_LINE = re.compile(r"\b([a-zA-Z0-9_.-]{1,128}\.lua)(?:\"\])?:(\d{1,7})\b", re.IGNORECASE)
OPERATION = re.compile(r"\battempt to (index|call|perform arithmetic|compare|concatenate)\b")


def game_process(pid):
    handle = open_process(0x1000, False, pid)  # PROCESS_QUERY_LIMITED_INFORMATION
    if not handle:
        return False
    try:
        image = ct.create_unicode_buffer(32768)
        size = win.DWORD(len(image))
        return bool(query_image(handle, 0, image, ct.byref(size))) and (
            PureWindowsPath(image.value).name.casefold() == "epicseven.exe"
        )
    finally:
        close_handle(handle)


def summarize(message):
    marker = MARKER.search(message)
    location = LUA_LINE.search(message)
    operation = OPERATION.search(message)
    if not (marker or (location and operation)):
        return None
    return {
        "marker": marker.group(1) if marker else "Lua error",
        "file": location.group(1) if location else None,
        "line": int(location.group(2)) if location else None,
        "operation": operation.group(1) if operation else None,
    }


def own_handle(stack, call, *args):
    ct.set_last_error(0)
    handle = call(*args)
    error = ct.get_last_error()
    if not handle:
        raise ct.WinError(error)
    stack.callback(close_handle, handle)
    if error == 183:  # ERROR_ALREADY_EXISTS
        raise RuntimeError("Another user-mode debug output monitor already owns the DBWIN channel.")
    return handle


def observe(output, seconds):
    with ExitStack() as stack:
        ready = own_handle(stack, create_event, None, False, False, "DBWIN_BUFFER_READY")
        data = own_handle(stack, create_event, None, False, False, "DBWIN_DATA_READY")
        mapping = own_handle(stack, create_mapping, win.HANDLE(-1), None, 4, 0, 4096, "DBWIN_BUFFER")
        view = map_view(mapping, 4, 0, 0, 4096)
        if not view:
            raise ct.WinError(ct.get_last_error())
        stack.callback(unmap_view, view)
        log = stack.enter_context(output.open("x", encoding="utf-8"))

        def emit(event, **fields):
            row = {"observed_utc": datetime.now(timezone.utc).isoformat(), "event": event, **fields}
            print(json.dumps(row), file=log, flush=True)

        emit("armed")
        set_event(ready)
        deadline = time.monotonic() + seconds
        matches = 0
        while time.monotonic() < deadline:
            status = wait_one(data, 100)
            if status == 258:  # WAIT_TIMEOUT
                continue
            if status != 0:
                raise ct.WinError(ct.get_last_error())
            pid = win.DWORD.from_address(view).value
            message = ct.string_at(view + 4, 4092).split(b"\0", 1)[0]
            set_event(ready)
            if game_process(pid):
                summary = summarize(message.decode("mbcs", errors="replace"))
                if summary:
                    emit("lua_error", pid=pid, **summary)
                    matches += 1
        emit("end", matches=matches)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output", type=Path, help="New JSONL file")
    parser.add_argument("--seconds", type=int, default=150)
    args = parser.parse_args()
    if args.seconds <= 0:
        parser.error("--seconds must be positive")
    observe(args.output, args.seconds)
