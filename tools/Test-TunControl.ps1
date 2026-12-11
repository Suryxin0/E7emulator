<# Check a second Windows TUN. -StoveSessionProbe captures follow-up TCP/3333 connections. #>
[CmdletBinding()]
param(
    [switch]$CheckConfig,
    [switch]$GameProbe,
    [switch]$StoveProbe,
    [switch]$StoveSessionProbe,
    [ValidateSet('Asia', 'Europe')][string]$Region = 'Asia'
)

$ErrorActionPreference = 'Stop'
$sessionIdleSeconds = 60
$sessionMaximumSeconds = 180
if ($StoveSessionProbe) {
    $StoveProbe = $true
}
if ($StoveProbe) {
    $GameProbe = $true
    if (Get-Process -Name EpicSeven -ErrorAction SilentlyContinue) {
        throw 'Close Epic Seven before starting the local response test.'
    }
}
$core = 'F:\Software\maoxiong-vpn\data\flutter_assets\assets\mihomo\current\mihomo-windows-amd64-v1.exe'
$runId = [Guid]::NewGuid().ToString('N')
$adapter = 'E7Route' + $runId.Substring(0, 8)
$subnet = '192.0.2.0/30'
$controlAddress = '192.0.2.2'
$target = $controlAddress
$targetName = if ($Region -eq 'Europe') { 'live-e-star-epic.game.playstove.com' } else { 'live-a-star-epic.game.playstove.com' }
$hostRoute = $null
$listen = [Net.Sockets.TcpListener]::new([Net.IPAddress]::Loopback, 0)
$client = $null
$peer = $null
$process = $null
$gameTools = Split-Path $PSScriptRoot -Parent
$logs = Join-Path $gameTools ('local\tun-control-' + $runId)
$null = New-Item -ItemType Directory -Force -Path $logs

function Get-GameTarget {
    $addresses = @(Resolve-DnsName -Name $targetName -Type A -DnsOnly |
        Where-Object Type -eq 'A' | Select-Object -ExpandProperty IPAddress -Unique)
    $cacheCheck = "import sys; sys.path.insert(0, sys.argv[1]); from test_stove_proxy_route import VPN, publisher_hosts; print(' '.join(a for a,n in publisher_hosts(VPN / 'mihomo/cache.db').items() if n == sys.argv[2]))"
    $confirmed = & python -I -B -c $cacheCheck $PSScriptRoot $targetName
    if ($LASTEXITCODE -ne 0 -or $addresses.Count -ne 1 -or
        $addresses[0] -ne $confirmed -or $confirmed -notmatch '^198\.(18|19)\.') {
        throw 'Current DNS and the verified VPN fake-IP mapping do not agree on a single test address.'
    }
    return $confirmed
}

function Invoke-StoveProbeRelay($proxyPeer, $expectedIp, $expectedName) {
    $proxyPeer.ReceiveTimeout = 5000
    $proxyStream = $proxyPeer.GetStream()
    $header = [Text.StringBuilder]::new()
    do {
        $next = $proxyStream.ReadByte()
        if ($next -lt 0 -or $header.Length -ge 8192) { throw 'Invalid proxy CONNECT header.' }
        $null = $header.Append([char]$next)
    } until ($header.ToString().EndsWith("`r`n`r`n", [StringComparison]::Ordinal))
    $requestLine = $header.ToString().Split("`r")[0]
    $destinations = [regex]::Escape($expectedIp) + '|' + [regex]::Escape($expectedName)
    if ($requestLine -notmatch "^CONNECT ($destinations):3333 HTTP/1\.[01]$") {
        throw 'The proxy CONNECT request did not target the selected STOVE game port.'
    }

    $localClient = [Net.Sockets.TcpClient]::new()
    $deadline = [Threading.CancellationTokenSource]::new([TimeSpan]::FromSeconds(10))
    try {
        $localClient.Connect([Net.IPAddress]::Loopback, 3333)
        $localStream = $localClient.GetStream()
        $ok = [Text.Encoding]::ASCII.GetBytes("HTTP/1.1 200 Connection Established`r`n`r`n")
        $proxyStream.Write($ok, 0, $ok.Length)
        $upload = $proxyStream.CopyToAsync($localStream, 8192, $deadline.Token)
        [void]$localStream.CopyToAsync($proxyStream, 8192, $deadline.Token).GetAwaiter().GetResult()
        if ($upload.IsFaulted) { [void]$upload.GetAwaiter().GetResult() }
    } finally {
        $deadline.Cancel()
        $localClient.Dispose()
        $deadline.Dispose()
    }
}

try {
    $listen.Start()
    $listenerPort = $listen.LocalEndpoint.Port
    $image = (Get-Process -Id $PID).ProcessName + '.exe'
    $extraProxy = ''
    $fallback = 'REJECT'
    $ruleName = 'E7-CONTROL'
    if ($GameProbe) {
        $target = Get-GameTarget
        $before = Find-NetRoute -RemoteIPAddress $target | Where-Object DestinationPrefix
        if ($before.InterfaceAlias -ne 'Meta' -or $before.DestinationPrefix -eq "$target/32") {
            throw 'Expected the current VPN to own the target without an existing host route.'
        }
        $settings = Join-Path $env:APPDATA 'maoxiong-vpn\service_core_setting.json'
        $upstream = [int]((Get-Content -LiteralPath $settings -Raw | ConvertFrom-Json).'mixed-port')
        $upstreamTest = [Net.Sockets.TcpClient]::new()
        try { $upstreamTest.Connect([Net.IPAddress]::Loopback, $upstream) }
        finally { $upstreamTest.Dispose() }
        $extraProxy = "  - {name: CURRENT-VPN, type: socks5, server: 127.0.0.1, port: $upstream, udp: true}"
        $fallback = 'CURRENT-VPN'
        $ruleName = 'E7-GAME'
        $image = 'EpicSeven.exe'
    }
    $config = Join-Path $logs 'control.yaml'
    $portRule = if ($StoveProbe) { ',(DST-PORT,3333)' } else { '' }
    @"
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
  - {name: $ruleName, type: http, server: 127.0.0.1, port: $listenerPort}
$extraProxy
rules:
  - AND,((NETWORK,TCP),(PROCESS-NAME,$image),(IP-CIDR,$target/32,no-resolve)$portRule),$ruleName
  - MATCH,$fallback
"@ | Set-Content -LiteralPath $config -Encoding ascii
    & $core -t -d $logs -f $config
    if ($LASTEXITCODE -ne 0) { throw 'Mihomo rejected the control configuration.' }
    if ($CheckConfig) { return }

    if (Get-NetAdapter -Name $adapter -ErrorAction SilentlyContinue) { throw "$adapter already exists." }
    if (Get-NetRoute -AddressFamily IPv4 -ErrorAction Stop | Where-Object {
        $_.DestinationPrefix -like '192.0.2.*/*'
    }) { throw 'Documentation network already has a specific route. Control cancelled.' }

    $stdout = Join-Path $logs 'proxy.log'
    $stderr = Join-Path $logs 'proxy-errors.log'
    Write-Output "Starting temporary adapter $adapter. Evidence: $logs"
    $process = Start-Process -FilePath $core -ArgumentList @('-d', ('"' + $logs + '"'), '-f', ('"' + $config + '"')) -WindowStyle Hidden -PassThru -RedirectStandardOutput $stdout -RedirectStandardError $stderr
    $deadline = [DateTime]::UtcNow.AddSeconds(45)
    do {
        $route = Get-NetRoute -DestinationPrefix $subnet -InterfaceAlias $adapter -ErrorAction SilentlyContinue
        if ($route -or $process.HasExited) { break }
        Start-Sleep -Milliseconds 200
    } while ([DateTime]::UtcNow -lt $deadline)
    if (-not $route) {
        $interface = Get-NetAdapter -Name $adapter -IncludeHidden -ErrorAction SilentlyContinue
        $adapterStatus = if ($interface) { $interface.Status } else { 'not enumerated' }
        $coreStatus = if ($process.HasExited) {
            $process.WaitForExit()
            "exited (code $($process.ExitCode))"
        } else {
            'still running at the 45-second route deadline'
        }
        $tail = (Get-Content -LiteralPath $stdout,$stderr -ErrorAction SilentlyContinue | Select-Object -Last 4) -join [Environment]::NewLine
        $details = "No on-link route on $adapter. Core $coreStatus. Adapter $adapterStatus. Evidence: $logs"
        @($details, $tail) | Set-Content -LiteralPath (Join-Path $logs 'startup-failure.txt') -Encoding utf8
        throw "$details$([Environment]::NewLine)$tail"
    }
    $winningRoute = Find-NetRoute -RemoteIPAddress $controlAddress | Where-Object { $_.DestinationPrefix }
    if ($winningRoute.InterfaceAlias -ne $adapter -or $winningRoute.DestinationPrefix -ne $subnet) {
        throw 'Windows did not select the isolated on-link route.'
    }
    if (Get-NetRoute -InterfaceAlias $adapter -DestinationPrefix '0.0.0.0/0' -ErrorAction SilentlyContinue) {
        throw 'Unexpected default route on the test adapter.'
    }
    if ($GameProbe) {
        if ((Get-GameTarget) -ne $target) { throw 'VPN mapping changed before the test.' }
        $hostRoute = New-NetRoute -DestinationPrefix "$target/32" -InterfaceIndex $route.InterfaceIndex -NextHop '0.0.0.0' -PolicyStore ActiveStore -ErrorAction Stop
        $selected = Find-NetRoute -RemoteIPAddress $target | Where-Object DestinationPrefix
        if ($selected.InterfaceAlias -ne $adapter -or $selected.DestinationPrefix -ne "$target/32") {
            throw 'Windows did not select the temporary host route.'
        }
        Write-Output "Ready. $targetName ($target) via $adapter. Start Epic Seven from STOVE. Waiting up to 120 seconds."
        $deadline = [DateTime]::UtcNow.AddSeconds(120)
        while (-not $listen.Pending() -and -not $process.HasExited -and [DateTime]::UtcNow -lt $deadline) {
            Start-Sleep -Milliseconds 100
        }
        if (-not $listen.Pending()) { throw "No new game connection observed. Evidence: $logs" }
    } else {
        $client = [Net.Sockets.TcpClient]::new()
        $connect = $client.ConnectAsync($target, 8765)
        $sent = $false
        $deadline = [DateTime]::UtcNow.AddSeconds(4)
        while (-not $listen.Pending() -and [DateTime]::UtcNow -lt $deadline) {
            if ($connect.IsCompleted -and -not $sent) {
                $connect.GetAwaiter().GetResult()
                $bytes = [Text.Encoding]::ASCII.GetBytes("route control`r`n")
                $client.GetStream().Write($bytes, 0, $bytes.Length)
                $sent = $true
            }
            Start-Sleep -Milliseconds 50
        }
        if (-not $listen.Pending()) { throw 'The local probe did not receive the control connection.' }
    }
    $peer = $listen.AcceptTcpClient()
    if ($StoveProbe) {
        Invoke-StoveProbeRelay $peer $target $targetName
    } else {
        $ok = [Text.Encoding]::ASCII.GetBytes("HTTP/1.1 200 Connection Established`r`n`r`n")
        $peer.GetStream().Write($ok, 0, $ok.Length)
    }
    $pattern = '\[TCP\].*\(' + [regex]::Escape($image) + '\).* --> ' + [regex]::Escape($target) + ':\d+ .*using ' + $ruleName + '\b'
    $deadline = [DateTime]::UtcNow.AddSeconds(3)
    do {
        $logged = Select-String -LiteralPath $stdout,$stderr -Pattern $pattern -Quiet
        if (-not $logged) { Start-Sleep -Milliseconds 100 }
    } while (-not $logged -and [DateTime]::UtcNow -lt $deadline)
    if (-not $logged) { throw 'Local accept observed; proxy rule attribution unconfirmed.' }
    if ($GameProbe -and (Get-GameTarget) -ne $target) { throw 'Target mapping changed during observation.' }
    Write-Output "PASS: $image -> $adapter -> local listener. Evidence: $logs"
    $connectionCount = 1

    if ($StoveSessionProbe) {
        $sessionDeadline = [DateTime]::UtcNow.AddSeconds($sessionMaximumSeconds)
        $idleDeadline = [DateTime]::UtcNow.AddSeconds($sessionIdleSeconds)
        Write-Output "Keeping the temporary route for up to $sessionMaximumSeconds seconds, with a $sessionIdleSeconds-second idle cutoff."
        while ([DateTime]::UtcNow -lt $sessionDeadline -and [DateTime]::UtcNow -lt $idleDeadline -and -not $process.HasExited) {
            if (-not $listen.Pending()) {
                Start-Sleep -Milliseconds 100
                continue
            }

            if ($peer) {
                $peer.Dispose()
                $peer = $null
            }
            $peer = $listen.AcceptTcpClient()
            Invoke-StoveProbeRelay $peer $target $targetName
            $peer.Dispose()
            $peer = $null
            $connectionCount++
            $idleDeadline = [DateTime]::UtcNow.AddSeconds($sessionIdleSeconds)
            Write-Output "Observed local game TCP/3333 connection #$connectionCount."
            if ((Get-GameTarget) -ne $target) { throw 'VPN mapping changed during the session observation.' }
        }
        Write-Output "Session observation ended after $connectionCount local TCP/3333 connection(s)."
    }
} finally {
    if ($peer) { $peer.Dispose() }
    if ($client) { $client.Dispose() }
    $listen.Stop()
    if ($hostRoute) {
        $hostRoute | Remove-NetRoute -Confirm:$false -ErrorAction Continue
    }
    if ($process) {
        if (-not $process.HasExited) { $process.Kill(); $process.WaitForExit() }
        $process.Dispose()
        $deadline = [DateTime]::UtcNow.AddSeconds(5)
        do {
            $remaining = Get-NetRoute -InterfaceAlias $adapter -DestinationPrefix $subnet -ErrorAction SilentlyContinue
            if (-not $remaining) { break }
            Start-Sleep -Milliseconds 200
        } while ([DateTime]::UtcNow -lt $deadline)
        if ($remaining) { throw "Control route still present on $adapter. Evidence: $logs" }
        if ($hostRoute) {
            if (Get-NetRoute -InterfaceIndex $route.InterfaceIndex -DestinationPrefix "$target/32" -ErrorAction SilentlyContinue) {
                throw 'Temporary host route still present.'
            }
            $restored = Find-NetRoute -RemoteIPAddress $target | Where-Object DestinationPrefix
            if ($restored.InterfaceAlias -ne $before.InterfaceAlias -or $restored.DestinationPrefix -ne $before.DestinationPrefix) {
                throw 'Temporary core stopped, but the prior VPN route was not restored.'
            }
        }
        Write-Output 'Temporary core stopped; test route absent.'
    }
}
