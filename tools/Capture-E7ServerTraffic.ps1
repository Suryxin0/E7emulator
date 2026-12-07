[CmdletBinding()]
param(
    [ValidateRange(30, 1800)]
    [int]$DurationSeconds = 240
)

$ErrorActionPreference = 'Stop'
$tshark = 'F:\Software\Wireshark\tshark.exe'
if (-not (Test-Path -LiteralPath $tshark -PathType Leaf)) {
    throw "Wireshark was not found at $tshark."
}

$adapter = Get-NetAdapter -Name 'Meta' -ErrorAction SilentlyContinue
if (-not $adapter -or $adapter.Status -ne 'Up') {
    throw 'Start the VPN TUN first. The Meta adapter must be Up before capture.'
}

$interfaceGuid = [Guid]::Parse([string]$adapter.InterfaceGuid)
$guid = $interfaceGuid.ToString('B').ToUpperInvariant()
$interfaces = @(& $tshark -D 2>$null)
if ($LASTEXITCODE -ne 0) {
    throw 'TShark could not enumerate capture interfaces.'
}

$interfaceLine = $interfaces | Where-Object { $_ -match [regex]::Escape($guid) } | Select-Object -First 1
if (-not $interfaceLine) {
    throw "TShark does not expose the active Meta adapter ($guid)."
}

$interfaceMatch = [regex]::Match($interfaceLine, '^\s*(\d+)\.')
if (-not $interfaceMatch.Success) {
    throw "Could not parse the TShark interface entry: $interfaceLine"
}

$repoRoot = Split-Path -Parent $PSScriptRoot
$captureDirectory = Join-Path $repoRoot 'local\protocol-captures'
New-Item -ItemType Directory -Path $captureDirectory -Force | Out-Null
$timestamp = Get-Date -Format 'yyyyMMdd-HHmmss'
$capturePath = Join-Path $captureDirectory "stove-gameserver-$timestamp.pcapng"
$interfaceNumber = $interfaceMatch.Groups[1].Value

# Capture all TCP to/from the game server IP (epic7-sc.game.playstove.com = 198.18.0.41 on Meta TUN).
# This covers both TCP 3333 (gateway crypto) and port 80 HTTP (startup config JSON carrying key_id /
# server_public_key).  Using 'host' instead of 'tcp port 3333' so the config request is not dropped.
# The game server IP is stable within a TUN session; adjust if the TUN routes it differently.
$gameServerIp = '198.18.0.41'
$bpfFilter = "host $gameServerIp"

Write-Output "Capturing all TCP to/from $gameServerIp on Meta for $DurationSeconds seconds."
Write-Output "  Covers TCP 3333 (gateway) and port 80 HTTP (startup config / key delivery)."
Write-Output 'Start the game through its normal STOVE launcher and open the hero list during capture.'
Write-Output "Capture file: $capturePath"

& $tshark -n -i $interfaceNumber -f $bpfFilter -s 262144 -a "duration:$DurationSeconds" -w $capturePath
if ($LASTEXITCODE -ne 0) {
    throw "TShark capture failed with exit code $LASTEXITCODE."
}

Write-Output "Capture complete: $capturePath"
