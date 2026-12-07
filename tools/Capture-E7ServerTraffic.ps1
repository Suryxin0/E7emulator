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

# Capture ALL traffic on the Meta TUN.  No BPF host filter: the TUN's virtual IP mapping
# can change between sessions (a previous capture saw the game server at 198.18.0.41, but
# that is not guaranteed).  Filtering by IP up front caused an empty capture once; capture
# everything and filter/extract offline with tshark instead.
$snaplen = 262144

Write-Output "Capturing ALL traffic on Meta for $DurationSeconds seconds."
Write-Output '  Post-filter offline:  tcp.port==3333 (gateway) and tcp.port==80 / http (config / key delivery).'
Write-Output 'Start the game through its normal STOVE launcher and open the hero list during capture.'
Write-Output "Capture file: $capturePath"

& $tshark -n -i $interfaceNumber -s $snaplen -a "duration:$DurationSeconds" -w $capturePath
if ($LASTEXITCODE -ne 0) {
    throw "TShark capture failed with exit code $LASTEXITCODE."
}

Write-Output "Capture complete: $capturePath"
