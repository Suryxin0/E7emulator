<# Check whether an already loaded lobby can show owned hero levels without a new TCP/3333 connection. #>
[CmdletBinding()]
param([switch]$CheckOnly)

$ErrorActionPreference = 'Stop'
$targetPath = (Resolve-Path 'F:\Software\Games\EpicSeven\EpicSeven.exe').Path
$ruleName = 'E7Emulator-HeroList-No3333'
$games = @(Get-Process -Name EpicSeven -ErrorAction SilentlyContinue)
if ($games.Count -ne 1) { throw 'Expected one running game at the lobby.' }
$game = $games[0]
$started = $game.StartTime
# .Path uses MainModule and can be empty even when a limited image-name query succeeds.
if (-not ('E7ImagePath' -as [type])) {
    Add-Type -TypeDefinition @'
using System;
using System.ComponentModel;
using System.Runtime.InteropServices;
using System.Text;
using Microsoft.Win32.SafeHandles;

public static class E7ImagePath {
    [DllImport("kernel32.dll", SetLastError = true)]
    private static extern SafeProcessHandle OpenProcess(uint access, bool inherit, int pid);

    [DllImport("kernel32.dll", CharSet = CharSet.Unicode, SetLastError = true)]
    private static extern bool QueryFullProcessImageName(SafeProcessHandle process, uint flags, StringBuilder path, ref int size);

    public static string Read(int pid) {
        const uint QueryLimitedInformation = 0x1000;
        using (var handle = OpenProcess(QueryLimitedInformation, false, pid)) {
            if (handle.IsInvalid) throw new Win32Exception(Marshal.GetLastWin32Error());
            int size = 32768;
            var path = new StringBuilder(size);
            if (!QueryFullProcessImageName(handle, 0, path, ref size))
                throw new Win32Exception(Marshal.GetLastWin32Error());
            return path.ToString();
        }
    }
}
'@
}
$imagePath = [E7ImagePath]::Read($game.Id)
if ($imagePath -ne $targetPath) { throw "Game executable path differs from the expected installation: $imagePath" }
$profiles = @(Get-NetFirewallProfile -PolicyStore ActiveStore)
if (-not $profiles -or @($profiles | Where-Object { $_.Enabled -ne 'True' -or $_.AllowLocalFirewallRules -eq 'False' }).Count) {
    throw 'Expected enabled Windows Firewall profiles accepting local rules.'
}
function Get-GameConnections {
    # Enumerate the TCP table, so failure to read it is distinguishable from an empty match.
    Get-NetTCPConnection -ErrorAction Stop | Where-Object {
        $_.OwningProcess -eq $game.Id -and $_.RemotePort -eq 3333 -and
        $_.State -in @('Established','SynSent','SynReceived','CloseWait')
    }
}
if (Get-GameConnections) { throw 'A TCP/3333 connection is already open. Wait at the lobby before testing.' }
if ($CheckOnly) { Write-Output "Verified PID $($game.Id): $imagePath. Firewall profiles and initial socket table checked."; return }
$principal = [Security.Principal.WindowsPrincipal][Security.Principal.WindowsIdentity]::GetCurrent()
if (-not $principal.IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)) {
    throw 'Use an administrator PowerShell for the temporary Windows Firewall rule.'
}
if (Get-NetFirewallRule -PolicyStore PersistentStore -ErrorAction Stop | Where-Object Name -eq $ruleName) {
    throw "Test rule already present. Remove that rule before retrying: Remove-NetFirewallRule -Name '$ruleName'"
}
$rule = $null
try {
    $rule = New-NetFirewallRule -Name $ruleName -DisplayName $ruleName -PolicyStore PersistentStore -Profile Any -Enabled True -Direction Outbound -Action Block -Program $targetPath -Protocol TCP -RemotePort 3333
    $active = Get-NetFirewallRule -PolicyStore ActiveStore -Name $ruleName
    $ports = $active | Get-NetFirewallPortFilter
    $app = $active | Get-NetFirewallApplicationFilter
    if ($active.Enabled -ne 'True' -or $active.Action -ne 'Block' -or $active.Direction -ne 'Outbound' -or
        $ports.Protocol -notin @('TCP', '6') -or $ports.RemotePort -ne '3333' -or $app.Program -ne $targetPath) {
        throw 'The expected outbound block is absent from the active firewall policy.'
    }
    if (Get-GameConnections) { throw 'Connection present when the rule became active; this run is inconclusive.' }
    Write-Output "Ready. Game PID $($game.Id). Open the hero list and read two levels now. Leave the list open."
    Write-Output 'The test rule will be removed after 40 seconds.'
    Start-Sleep -Seconds 40
    $current = Get-Process -Id $game.Id -ErrorAction SilentlyContinue
    if (-not $current -or $current.StartTime -ne $started) { throw 'The original game process exited during the observation.' }
    if (Get-GameConnections) { throw 'A matching socket was visible at the end; interpret this run as inconclusive.' }
} finally {
    if ($rule) {
        Remove-NetFirewallRule -PolicyStore PersistentStore -Name $ruleName
        if (Get-NetFirewallRule -PolicyStore ActiveStore -Name $ruleName -ErrorAction SilentlyContinue) {
            throw "Test rule still present. Remove-NetFirewallRule -Name '$ruleName'"
        }
        Write-Output 'Test rule removed.'
    }
}
