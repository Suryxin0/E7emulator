[CmdletBinding()]
param(
    [ValidateRange(10, 600)]
    [int]$WaitSeconds = 180,
    [string]$OutputPath,
    [switch]$DryRun
)

$ErrorActionPreference = 'Stop'
$repoRoot = Split-Path -Parent $PSScriptRoot
$clientPath = 'F:\Software\STOVE\Games\EpicSeven\EpicSeven.exe'
$loaderPath = 'F:\Software\STOVE\Games\EpicSeven\ucldr_Epic7_GL_loader_x64.exe'
$expectedLoaderSha256 = '42495a94a35a8744d62eb9ab520ed9bcfa4b244a3cf25fd5bd2fb20ac6a544c2'
$debuggerPath = 'F:\Software\x64dbg\release\x64\x64dbg.exe'
$breakpointScript = Join-Path $PSScriptRoot 'x64dbg\stove_loader_diagnostics.x64dbg'
if (-not $OutputPath) {
    $OutputPath = Join-Path $repoRoot ("local\stove-loader-x64dbg-observer-{0}.jsonl" -f (Get-Date -Format 'yyyyMMdd-HHmmss'))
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

foreach ($requiredPath in @($clientPath, $loaderPath, $debuggerPath, $breakpointScript)) {
    if (-not (Test-Path -LiteralPath $requiredPath -PathType Leaf)) {
        throw "Required file not found: $requiredPath"
    }
}

$actualLoaderSha256 = (Get-FileHash -LiteralPath $loaderPath -Algorithm SHA256).Hash.ToLowerInvariant()
if ($actualLoaderSha256 -ne $expectedLoaderSha256) {
    throw "The installed Wellbia loader does not match the analyzed version. Expected $expectedLoaderSha256, got $actualLoaderSha256."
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
    throw 'Run this observer from an elevated PowerShell window so x64dbg can attach to the Wellbia loader.'
}

if ($DryRun) {
    Write-ObserverEvent 'dry_run_passed' @{ expected_sha256 = $expectedLoaderSha256; actual_sha256 = $actualLoaderSha256 }
    Write-Output "PASS: installed Wellbia loader SHA-256 matches version 2026.9.22.469 ($actualLoaderSha256)."
    Write-Output "Debugger: $debuggerPath"
    Write-Output "Breakpoints: $breakpointScript"
    Write-Output "The observer waits up to $WaitSeconds seconds for ucldr_Epic7_GL_loader_x64.exe, launches x64dbg, then exits."
    Write-Output "Status log: $OutputPath"
    return
}

if (Get-Process -Name ucldr_Epic7_GL_loader_x64 -ErrorAction SilentlyContinue) {
    throw 'The Wellbia loader is already running. Start this observer before launching Epic Seven from STOVE.'
}

Write-ObserverEvent 'armed' @{ expected_sha256 = $expectedLoaderSha256; wait_seconds = $WaitSeconds }
Write-Output "Observer status log: $OutputPath"
Write-Output "Waiting up to $WaitSeconds seconds for ucldr_Epic7_GL_loader_x64.exe. Start Epic Seven from STOVE now."

$deadline = [DateTime]::UtcNow.AddSeconds($WaitSeconds)
$loaderProcess = $null
$queryErrorLogged = $false
$lastCandidateSignature = ''
do {
    try {
        $candidates = @(Get-CimInstance Win32_Process -Filter "Name = 'ucldr_Epic7_GL_loader_x64.exe'" -ErrorAction Stop)
        $matchingPaths = @($candidates | Where-Object { $_.ExecutablePath -and $_.ExecutablePath -ieq $loaderPath })
        if ($matchingPaths.Count -gt 0) {
            $loaderProcess = $matchingPaths[0]
            Write-ObserverEvent 'loader_detected' @{ pid = [int]$loaderProcess.ProcessId; path_verified = $true }
        } elseif ($candidates.Count -eq 1 -and -not $candidates[0].ExecutablePath) {
            $loaderProcess = $candidates[0]
            Write-ObserverEvent 'loader_detected' @{ pid = [int]$loaderProcess.ProcessId; path_verified = $false; selection = 'unique Wellbia loader because WMI hid ExecutablePath' }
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
    if (-not $loaderProcess) { Start-Sleep -Milliseconds 100 }
} while (-not $loaderProcess -and [DateTime]::UtcNow -lt $deadline)

if (-not $loaderProcess) {
    Write-ObserverEvent 'loader_not_found' @{ wait_seconds = $WaitSeconds }
    throw "No verified Wellbia loader appeared within $WaitSeconds seconds."
}

$loaderProcessId = [int]$loaderProcess.ProcessId
$runStamp = Get-Date -Format 'yyyyMMdd-HHmmss'
$launchScriptPath = Join-Path $outputDirectory ("stove-loader-x64dbg-attach-{0}-{1}.x64dbg" -f $loaderProcessId, $runStamp)
$debuggerUserDir = Join-Path $outputDirectory ("x64dbg-loader-session-{0}-{1}" -f $loaderProcessId, $runStamp)
$null = New-Item -ItemType Directory -Force -Path $debuggerUserDir
$diagnosticCommands = Get-Content -LiteralPath $breakpointScript -Raw
$launchScript = @"
attach $loaderProcessId
cmp `$pid, .$loaderProcessId
jne attach_failed
log "E7_LOADER_ATTACH_OK pid=$loaderProcessId"
$diagnosticCommands
jmp script_end
attach_failed:
log "E7_LOADER_ATTACH_FAILED expected_pid=$loaderProcessId actual_pid={`$pid}"
ret
script_end:
ret
"@
[System.IO.File]::WriteAllText($launchScriptPath, $launchScript, [System.Text.UTF8Encoding]::new($false))
$arguments = '-userdir "{0}" -cf "{1}"' -f $debuggerUserDir, $launchScriptPath

try {
    $debuggerProcess = Start-Process -FilePath $debuggerPath -ArgumentList $arguments -PassThru -WindowStyle Normal -ErrorAction Stop
} catch {
    Write-ObserverEvent 'debugger_start_error' @{ pid = $loaderProcessId; script = $launchScriptPath; error_type = $_.Exception.GetType().Name; message = $_.Exception.Message }
    throw
}

Write-ObserverEvent 'debugger_started' @{ loader_pid = $loaderProcessId; debugger_pid = $debuggerProcess.Id; attach_script = $launchScriptPath; user_dir = $debuggerUserDir; attach_arguments = $arguments }
Write-Output "Started x64dbg PID $($debuggerProcess.Id) for Wellbia loader PID $loaderProcessId."
Write-Output "Attach script: $launchScriptPath"
Write-Output "Isolated x64dbg profile: $debuggerUserDir"
Write-Output 'The observer is finished. Confirm E7_LOADER_ATTACH_OK before pressing F9.'
