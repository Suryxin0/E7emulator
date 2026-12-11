[CmdletBinding()]
param(
    [ValidateRange(10, 600)]
    [int]$WaitSeconds = 180,
    [string]$OutputPath,
    [switch]$DryRun
)

$ErrorActionPreference = 'Stop'
$repoRoot = Split-Path -Parent $PSScriptRoot
$expectedSha256 = 'a44a49539a79f0ef05586d6fbc0eac166ff3f8cff8a223464c57a5ff8353fb98'
$clientPath = 'F:\Software\STOVE\Games\EpicSeven\EpicSeven.exe'
$debuggerPath = 'F:\Software\x64dbg\release\x64\x64dbg.exe'
$breakpointScript = Join-Path $PSScriptRoot 'x64dbg\stove_startup_diagnostics.x64dbg'
if (-not $OutputPath) {
    $OutputPath = Join-Path $repoRoot ("local\stove-x64dbg-observer-{0}.jsonl" -f (Get-Date -Format 'yyyyMMdd-HHmmss'))
}

function Write-ObserverEvent {
    param(
        [Parameter(Mandatory = $true)][string]$EventName,
        [hashtable]$Fields = @{}
    )

    $record = [ordered]@{
        observed_utc = [DateTime]::UtcNow.ToString('o')
        event = $EventName
    }
    foreach ($key in $Fields.Keys) {
        $record[$key] = $Fields[$key]
    }
    $line = ($record | ConvertTo-Json -Depth 4 -Compress) + [Environment]::NewLine
    [System.IO.File]::AppendAllText($OutputPath, $line, [System.Text.UTF8Encoding]::new($false))
}

foreach ($requiredPath in @($clientPath, $debuggerPath, $breakpointScript)) {
    if (-not (Test-Path -LiteralPath $requiredPath -PathType Leaf)) {
        throw "Required file not found: $requiredPath"
    }
}

$actualSha256 = (Get-FileHash -LiteralPath $clientPath -Algorithm SHA256).Hash.ToLowerInvariant()
if ($actualSha256 -ne $expectedSha256) {
    throw "The installed EpicSeven.exe does not match the build-28 addresses in this script. Expected $expectedSha256, got $actualSha256."
}

$outputDirectory = Split-Path -Parent $OutputPath
if (-not (Test-Path -LiteralPath $outputDirectory -PathType Container)) {
    $null = New-Item -ItemType Directory -Force -Path $outputDirectory
}
if (Test-Path -LiteralPath $OutputPath) {
    throw "Observer output already exists. Choose a new path: $OutputPath"
}

$identity = [Security.Principal.WindowsIdentity]::GetCurrent()
$principal = New-Object Security.Principal.WindowsPrincipal($identity)
$isAdministrator = $principal.IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)
if (-not $isAdministrator -and -not $DryRun) {
    throw 'Run this observer from an elevated PowerShell window so x64dbg can attach to EpicSeven.exe.'
}

if ($DryRun) {
    Write-ObserverEvent 'dry_run_passed' @{ expected_sha256 = $expectedSha256; actual_sha256 = $actualSha256 }
    Write-Output "PASS: installed client SHA-256 matches build 1.0.1053.0 ($actualSha256)."
    Write-Output "Debugger: $debuggerPath"
    Write-Output "Breakpoints: $breakpointScript"
    Write-Output "The observer waits up to $WaitSeconds seconds for EpicSeven.exe, launches x64dbg, then exits."
    Write-Output "Status log: $OutputPath"
    return
}

Write-ObserverEvent 'armed' @{ expected_sha256 = $expectedSha256; wait_seconds = $WaitSeconds }
Write-Output "Observer status log: $OutputPath"

$deadline = [DateTime]::UtcNow.AddSeconds($WaitSeconds)
$gameProcess = $null
$queryErrorLogged = $false
$lastCandidateSignature = ''
Write-Output "Waiting up to $WaitSeconds seconds for the STOVE EpicSeven.exe process."

do {
    try {
        $candidates = @(Get-CimInstance Win32_Process -Filter "Name = 'EpicSeven.exe'" -ErrorAction Stop)
        $matchingPaths = @($candidates | Where-Object { $_.ExecutablePath -and $_.ExecutablePath -ieq $clientPath })
        if ($matchingPaths.Count -gt 0) {
            $gameProcess = $matchingPaths[0]
            Write-ObserverEvent 'client_detected' @{ pid = [int]$gameProcess.ProcessId; path_verified = $true }
        } elseif ($candidates.Count -eq 1 -and -not $candidates[0].ExecutablePath) {
            $gameProcess = $candidates[0]
            Write-ObserverEvent 'client_detected' @{ pid = [int]$gameProcess.ProcessId; path_verified = $false; selection = 'unique EpicSeven.exe because WMI hid ExecutablePath' }
        } elseif ($candidates.Count -gt 0) {
            $candidateSignature = (@($candidates | ForEach-Object { [string]$_.ProcessId }) -join ',')
            if ($candidateSignature -ne $lastCandidateSignature) {
                Write-ObserverEvent 'candidate_path_unmatched' @{ candidate_count = $candidates.Count; paths_available = @($candidates | Where-Object { $_.ExecutablePath }).Count }
                $lastCandidateSignature = $candidateSignature
            }
        }
    } catch {
        if (-not $queryErrorLogged) {
            Write-ObserverEvent 'process_query_error' @{ error_type = $_.Exception.GetType().Name }
            $queryErrorLogged = $true
        }
    }

    if (-not $gameProcess) {
        Start-Sleep -Milliseconds 200
    }
} while (-not $gameProcess -and [DateTime]::UtcNow -lt $deadline)

if (-not $gameProcess) {
    Write-ObserverEvent 'client_not_found' @{ wait_seconds = $WaitSeconds }
    throw "No process from the verified installation appeared within $WaitSeconds seconds."
}

$clientProcessId = [int]$gameProcess.ProcessId
$runStamp = Get-Date -Format 'yyyyMMdd-HHmmss'
$launchScriptPath = Join-Path $outputDirectory ("stove-x64dbg-attach-{0}-{1}.x64dbg" -f $clientProcessId, $runStamp)
$debuggerUserDir = Join-Path $outputDirectory ("x64dbg-session-{0}-{1}" -f $clientProcessId, $runStamp)
$null = New-Item -ItemType Directory -Force -Path $debuggerUserDir
$diagnosticCommands = Get-Content -LiteralPath $breakpointScript -Raw
$launchScript = @"
attach $clientProcessId
cmp `$pid, .$clientProcessId
jne attach_failed
log "E7_ATTACH_OK pid=$clientProcessId"
$diagnosticCommands
jmp script_end
attach_failed:
log "E7_ATTACH_FAILED expected_pid=$clientProcessId actual_pid={`$pid}"
ret
script_end:
ret
"@
[System.IO.File]::WriteAllText($launchScriptPath, $launchScript, [System.Text.UTF8Encoding]::new($false))

# Keep attach and breakpoint commands in one file. x64dbg executes -cf during startup.
$arguments = '-userdir "{0}" -cf "{1}"' -f $debuggerUserDir, $launchScriptPath
try {
    $debuggerProcess = Start-Process -FilePath $debuggerPath -ArgumentList $arguments -PassThru -WindowStyle Normal -ErrorAction Stop
} catch {
    Write-ObserverEvent 'debugger_start_error' @{ pid = $clientProcessId; script = $launchScriptPath; error_type = $_.Exception.GetType().Name; message = $_.Exception.Message }
    throw
}
Write-ObserverEvent 'debugger_started' @{ client_pid = $clientProcessId; debugger_pid = $debuggerProcess.Id; attach_script = $launchScriptPath; user_dir = $debuggerUserDir; attach_arguments = $arguments }
Write-Output "Started x64dbg PID $($debuggerProcess.Id) for EpicSeven.exe PID $clientProcessId."
Write-Output "Attach script: $launchScriptPath"
Write-Output "Isolated x64dbg profile: $debuggerUserDir"
Write-Output 'The observer is finished. Confirm E7_ATTACH_OK before pressing F9.'
