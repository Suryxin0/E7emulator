<#
Capture the STOVE game/gateway TCP streams through a temporary process-scoped TUN.

The script leaves the existing VPN route in place for the upstream connections.
Only the selected Epic Seven publisher fake IPs are sent to the local CONNECT
capture proxy.  Run from an elevated PowerShell while the game is closed.
#>
[CmdletBinding()]
param(
    [ValidateRange(30, 1800)]
    [int]$DurationSeconds = 240,
    [string[]]$TargetHost = @(
        'live-a-star-epic.game.playstove.com',
        'live-a-gate-epic.game.playstove.com'
    )
)

$ErrorActionPreference = 'Stop'
$repoRoot = Split-Path -Parent $PSScriptRoot
$core = 'F:\Software\maoxiong-vpn\data\flutter_assets\assets\mihomo\current\mihomo-windows-amd64-v1.exe'
$settingsPath = Join-Path $env:APPDATA 'maoxiong-vpn\service_core_setting.json'
$cachePath = Join-Path $env:APPDATA 'maoxiong-vpn\mihomo\cache.db'
$runId = [Guid]::NewGuid().ToString('N')
$adapter = 'E7Gateway' + $runId.Substring(0, 8)
$subnet = '192.0.2.0/30'
$logs = Join-Path $repoRoot ('local\gateway-capture-' + $runId)
$outputPrefix = Join-Path $logs 'stream'
$configPath = Join-Path $logs 'mihomo.yaml'
$mapPath = Join-Path $logs 'host-map.json'
$proxyOutput = Join-Path $logs 'capture-proxy.log'
$proxyError = Join-Path $logs 'capture-proxy-error.log'
$coreOutput = Join-Path $logs 'mihomo.log'
$coreError = Join-Path $logs 'mihomo-error.log'
$listener = [Net.Sockets.TcpListener]::new([Net.IPAddress]::Loopback, 0)
$client = $null
$coreProcess = $null
$captureProcess = $null
$hostRoutes = @()

if (-not (Test-Path -LiteralPath $core -PathType Leaf)) { throw "Mihomo was not found at $core." }
if (-not (Test-Path -LiteralPath $cachePath -PathType Leaf)) { throw "Mihomo cache was not found at $cachePath." }
if (-not (Test-Path -LiteralPath $settingsPath -PathType Leaf)) { throw "VPN settings were not found at $settingsPath." }
if (Get-Process -Name EpicSeven -ErrorAction SilentlyContinue) { throw 'Close Epic Seven before starting the capture.' }
$principal = [Security.Principal.WindowsPrincipal][Security.Principal.WindowsIdentity]::GetCurrent()
if (-not $principal.IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)) {
    throw 'Run this script from an elevated PowerShell. The temporary TUN and /32 routes require Administrator rights.'
}

try {
    New-Item -ItemType Directory -Force -Path $logs | Out-Null
    $mixedPort = [int]((Get-Content -LiteralPath $settingsPath -Raw | ConvertFrom-Json).'mixed-port')
    $mapJson = $null
    for ($attempt = 1; $attempt -le 20 -and -not $mapJson; $attempt++) {
        # A freshly restarted Fake-IP TUN can have an empty cache until the
        # target names are resolved once.  Trigger that lookup before reading
        # the cache.  export_mihomo_host_map.py still validates the forward
        # and reverse records, so a real DNS answer cannot be mistaken for a
        # usable Fake-IP mapping.
        foreach ($target in $TargetHost) {
            try {
                Resolve-DnsName -Name $target -Type A -DnsOnly -ErrorAction SilentlyContinue | Out-Null
            } catch {
                # The exporter below remains the source of truth.  A transient
                # resolver error should not terminate the retry loop.
            }
        }
        $candidate = & python -B -X utf8 (Join-Path $repoRoot 'tools\export_mihomo_host_map.py') $cachePath @TargetHost
        if ($LASTEXITCODE -eq 0 -and $candidate) {
            $mapJson = ($candidate -join [Environment]::NewLine)
            break
        }
        if ($attempt -lt 20) { Start-Sleep -Seconds 1 }
    }
    if (-not $mapJson) {
        throw 'Could not obtain verified Mihomo fake-IP mappings. Keep TUN/Fake-IP enabled and retry after resolving the target hosts once.'
    }
    # Python accepts both forms, but avoid a BOM where PowerShell 5.1 can do so.
    if ($PSVersionTable.PSVersion.Major -ge 6) {
        $mapJson | Set-Content -LiteralPath $mapPath -Encoding utf8NoBOM
    } else {
        [System.IO.File]::WriteAllText($mapPath, $mapJson, [System.Text.UTF8Encoding]::new($false))
    }
    # Windows PowerShell 5.1 has no ConvertFrom-Json -AsHashtable.
    $mapping = $mapJson | ConvertFrom-Json
    $targets = @($mapping.PSObject.Properties | Select-Object -ExpandProperty Name)

    $listener.Start()
    $capturePort = $listener.LocalEndpoint.Port
    $listener.Stop()
    $captureArgs = @(
        (Join-Path $repoRoot 'tools\capture_gateway_connect.py'),
        '--listen', [string]$capturePort,
        '--output', $outputPrefix,
        '--map-json', $mapPath,
        '--upstream-socks', "127.0.0.1:$mixedPort"
    )
    $captureProcess = Start-Process -FilePath 'python' -ArgumentList $captureArgs -WindowStyle Hidden -PassThru -RedirectStandardOutput $proxyOutput -RedirectStandardError $proxyError

    $proxyLines = @(
        "  - {name: E7-GATEWAY-CAPTURE, type: http, server: 127.0.0.1, port: $capturePort}",
        "  - {name: CURRENT-VPN, type: socks5, server: 127.0.0.1, port: $mixedPort, udp: true}"
    )
    $rules = @()
    foreach ($target in $targets) {
        $rules += "  - AND,((NETWORK,TCP),(PROCESS-NAME,EpicSeven.exe),(IP-CIDR,$target/32,no-resolve)),E7-GATEWAY-CAPTURE"
    }
    $config = @"
mode: rule
log-level: info
find-process-mode: always
ipv6: false
dns:
  enable: false
  fake-ip-range: 192.0.2.1/30
tun:
  enable: true
  device: $adapter
  stack: gvisor
  auto-route: false
  auto-detect-interface: false
  strict-route: false
  dns-mode: disabled
  dns-hijack: []
proxies:
$($proxyLines -join "`n")
rules:
$($rules -join "`n")
  - MATCH,CURRENT-VPN
"@
    $config | Set-Content -LiteralPath $configPath -Encoding ascii
    & $core -t -d $logs -f $configPath
    if ($LASTEXITCODE -ne 0) { throw 'Mihomo rejected the capture configuration.' }
    $coreProcess = Start-Process -FilePath $core -ArgumentList @('-d', $logs, '-f', $configPath) -WindowStyle Hidden -PassThru -RedirectStandardOutput $coreOutput -RedirectStandardError $coreError
    $deadline = [DateTime]::UtcNow.AddSeconds(45)
    do {
        $route = Get-NetRoute -DestinationPrefix $subnet -InterfaceAlias $adapter -ErrorAction SilentlyContinue
        if ($route -or $coreProcess.HasExited) { break }
        Start-Sleep -Milliseconds 200
    } while ([DateTime]::UtcNow -lt $deadline)
    if (-not $route) { throw "Mihomo did not create the temporary TUN. Evidence: $logs" }

    foreach ($target in $targets) {
        $before = Find-NetRoute -RemoteIPAddress $target | Where-Object DestinationPrefix | Select-Object -First 1
        if (-not $before) { throw "No current route found for fake IP $target." }
        $hostRoutes += New-NetRoute -DestinationPrefix "$target/32" -InterfaceIndex $route.InterfaceIndex -NextHop '0.0.0.0' -PolicyStore ActiveStore -ErrorAction Stop
        $selected = Find-NetRoute -RemoteIPAddress $target | Where-Object DestinationPrefix | Select-Object -First 1
        if ($selected.InterfaceAlias -ne $adapter -or $selected.DestinationPrefix -ne "$target/32") {
            throw "Windows did not select the temporary route for $target."
        }
    }

    Write-Output "Capture ready for $($TargetHost -join ', '). Evidence: $logs"
    Write-Output "Start Epic Seven through STOVE and wait until the normal login/lobby screen appears."
    Write-Output "The capture runs for $DurationSeconds seconds after this point."
    Start-Sleep -Seconds $DurationSeconds
}
finally {
    foreach ($hostRoute in $hostRoutes) {
        $hostRoute | Remove-NetRoute -Confirm:$false -ErrorAction SilentlyContinue
    }
    if ($coreProcess) {
        if (-not $coreProcess.HasExited) { $coreProcess.Kill(); $coreProcess.WaitForExit() }
        $coreProcess.Dispose()
    }
    if ($captureProcess) {
        if (-not $captureProcess.HasExited) { $captureProcess.Kill(); $captureProcess.WaitForExit() }
        $captureProcess.Dispose()
    }
    if ($listener) { $listener.Stop() }
    Write-Output "Capture artifacts are under $logs"
}
