# Run in an administrator PowerShell window. Captures Windows file I/O metadata only.
[CmdletBinding()]
param()

$ErrorActionPreference = 'Stop'
$identity = [Security.Principal.WindowsIdentity]::GetCurrent()
if (-not ([Security.Principal.WindowsPrincipal]$identity).IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)) {
    throw 'Run this script in an administrator PowerShell window.'
}
if (Get-Process EpicSeven -ErrorAction SilentlyContinue) {
    throw 'Exit Epic Seven before starting this observation.'
}
$directory = Join-Path (Split-Path $PSScriptRoot -Parent) ('local/startup-files-' + (Get-Date -Format 'yyyyMMdd-HHmmss'))
New-Item -ItemType Directory -Path $directory | Out-Null
$traceName = "E7StartupFileIO_$PID"
$etl = Join-Path $directory 'fileio.etl'
$probePath = Join-Path $directory 'read-check.txt'
[IO.File]::WriteAllText($probePath, 'E7 file-read positive control')

function Read-ProcessFiles([int]$TargetPid) {
    $filter = "*[System[Execution[@ProcessID='$TargetPid'] and (EventID=12 or EventID=14 or EventID=15)]]"
    $query = [Diagnostics.Eventing.Reader.EventLogQuery]::new($etl, 'FilePath', $filter)
    $reader = [Diagnostics.Eventing.Reader.EventLogReader]::new($query)
    $paths = @{}
    try {
        while ($null -ne ($event = $reader.ReadEvent())) {
            try {
                $fields = @{}
                foreach ($field in ([xml]$event.ToXml()).Event.EventData.Data) {
                    $fields[[string]$field.Name] = [string]$field.'#text'
                }
                $object = $fields['FileObject']
                if (-not $object) { continue }
                switch ($event.Id) {
                    12 { $paths[$object] = $fields['FileName'] }
                    14 { $paths.Remove($object); continue }
                    15 { }
                }
                [pscustomobject]@{
                    time = $event.TimeCreated.ToUniversalTime().ToString('o')
                    operation = if ($event.Id -eq 15) { 'read' } else { 'open' }
                    path = $paths[$object]
                    bytes = $fields['IOSize']
                    offset = $fields['ByteOffset']
                }
            } finally { $event.Dispose() }
        }
    } finally { $reader.Dispose() }
}

# Waiting for the release loader keeps the machine-wide ETL short.
Write-Host 'Ready. Start Epic Seven normally from STOVE within 3 minutes.'
$deadline = (Get-Date).AddMinutes(3)
do {
    $loader = Get-Process ucldr_Epic7_GL_loader_x64 -ErrorAction SilentlyContinue | Select-Object -First 1
    if ($loader) { break }
    Start-Sleep -Milliseconds 100
} while ((Get-Date) -lt $deadline)
if (-not $loader) { throw 'Release loader was not observed. No trace started.' }

$traceStart = [DateTimeOffset]::Now
$logman = Join-Path ([Environment]::SystemDirectory) 'logman.exe'
& $logman create trace $traceName -p Microsoft-Windows-Kernel-File 0x1B0 4 -o $etl -f bincirc -max 128 -ets
if ($LASTEXITCODE -ne 0) { throw 'Windows did not start the file I/O trace.' }
try {
    [void][IO.File]::ReadAllBytes($probePath)
    $deadline = (Get-Date).AddSeconds(20)
    do {
        $game = Get-Process EpicSeven -ErrorAction SilentlyContinue | Select-Object -First 1
        if ($game) { break }
        Start-Sleep -Milliseconds 100
    } while ((Get-Date) -lt $deadline)
    if (-not $game) { throw 'No game process appeared within 20 seconds.' }
    Start-Sleep -Seconds 20
} finally {
    & $logman stop $traceName -ets
    if ($LASTEXITCODE -ne 0) { throw "Could not stop trace $traceName." }
}

$control = @(Read-ProcessFiles $PID | Where-Object { $_.path -like '*\read-check.txt' -and $_.operation -eq 'read' })
$unresolved = 0
$rows = @(Read-ProcessFiles $game.Id | ForEach-Object {
    if (-not $_.path -and $_.operation -eq 'read') { $unresolved++ }
    if ($_.path -match '(?i)\\(?:EpicSeven|STOVEPCSDK3)\\(.+)$') {
        [pscustomobject]@{
            time = $_.time
            operation = $_.operation
            path = ($_.path -replace '(?i)^.*?(?=\\(?:EpicSeven|STOVEPCSDK3)\\)', '' -replace '(?i)[0-9a-f]{8}(?:-[0-9a-f]{4}){3}-[0-9a-f]{12}', '<guid>' -replace '\d{6,}', '<id>')
            bytes = $_.bytes
            offset = $_.offset
        }
    }
})
$rows | Export-Csv -NoTypeInformation -Encoding utf8 -LiteralPath (Join-Path $directory 'files.csv')
[ordered]@{ traceStart = $traceStart.ToString('o'); gameStart = $game.StartTime.ToUniversalTime().ToString('o')
    gamePid = $game.Id; controlReadEvents = $control.Count; retained = $rows.Count
    unresolvedReadEvents = $unresolved } | ConvertTo-Json | Set-Content -Encoding utf8 -LiteralPath (Join-Path $directory 'summary.json')
if ($control.Count -eq 0 -or $rows.Count -eq 0) {
    throw "No usable control or game events. Short raw trace retained in $directory for diagnosis."
}
Remove-Item -LiteralPath $etl
Write-Host "Observation complete: $directory"
