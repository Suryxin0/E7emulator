<#
.SYNOPSIS
Samples STOVE and EpicSeven process presence and established TCP counts on Windows.
.DESCRIPTION
Writes one JSON object per sample to standard output. Addresses, packet contents,
and command lines are omitted. A snapshot cannot detect traffic over an existing
connection or guarantee that a short-lived connection was observed.
#>
[CmdletBinding()]
param(
    [ValidateRange(1, 3600)]
    [int]$IntervalSeconds = 2,
    [ValidateRange(1, 86400)]
    [int]$Samples = 1,
    [string]$StopFile
)

$ErrorActionPreference = 'Stop'
for ($sample = 0; $sample -lt $Samples; $sample++) {
    if ($StopFile -and (Test-Path -LiteralPath $StopFile)) { break }
    $timestamp = [DateTimeOffset]::Now.ToString('o')
    $processes = @(Get-Process -Name STOVE,EpicSeven -ErrorAction SilentlyContinue)
    $counts = @{}
    foreach ($process in $processes) { $counts[$process.Id] = 0 }

    $connections = & netstat.exe -ano
    if ($LASTEXITCODE -ne 0) { throw "netstat failed with exit code $LASTEXITCODE" }
    foreach ($connection in $connections) {
        if ($connection -match '^\s*TCP\s+\S+\s+\S+\s+ESTABLISHED\s+(\d+)\s*$') {
            $owner = [int]$Matches[1]
            if ($counts.ContainsKey($owner)) { $counts[$owner]++ }
        }
    }

    $rows = @(foreach ($process in $processes) {
        [ordered]@{ name = $process.ProcessName; pid = $process.Id; establishedTcp = $counts[$process.Id] }
    })
    [ordered]@{ timestamp = $timestamp; processes = $rows } | ConvertTo-Json -Depth 3 -Compress
    if ($sample + 1 -lt $Samples) { Start-Sleep -Seconds $IntervalSeconds }
}
