[CmdletBinding()]
param(
    [ValidateRange(10, 600)]
    [int]$WaitSeconds = 120,
    [string]$OutputDirectory,
    [switch]$DryRun
)

$ErrorActionPreference = 'Stop'
$repoRoot = Split-Path -Parent $PSScriptRoot
$loaderPath = 'D:\Cheats\elysium\ElysiumE7Loader Steam and Stove.exe'
$expectedLoaderSha256 = 'bb53ca65217451fdcfb52eb48a78ee16fb25c30f53bf001dd2adafdd1706fe14'
$sourcePath = Join-Path $env:LOCALAPPDATA 'Temp\WinMem.sys'
if (-not $OutputDirectory) {
    $OutputDirectory = Join-Path $repoRoot ("local\elysium-driver-capture-{0}" -f (Get-Date -Format 'yyyyMMdd-HHmmss'))
}

if (-not (Test-Path -LiteralPath $loaderPath -PathType Leaf)) {
    throw "Elysium loader not found: $loaderPath"
}
$actualLoaderSha256 = (Get-FileHash -LiteralPath $loaderPath -Algorithm SHA256).Hash.ToLowerInvariant()
if ($actualLoaderSha256 -ne $expectedLoaderSha256) {
    throw "The Elysium loader changed. Expected $expectedLoaderSha256, got $actualLoaderSha256."
}

if (Test-Path -LiteralPath $OutputDirectory) {
    throw "Output directory already exists. Choose a new path: $OutputDirectory"
}

if ($DryRun) {
    Write-Output "PASS: Elysium loader SHA-256 matches ($actualLoaderSha256)."
    Write-Output "Capture source: $sourcePath"
    Write-Output "Output directory: $OutputDirectory"
    Write-Output "The capture waits up to $WaitSeconds seconds for WinMem.sys and copies it without loading or modifying it."
    return
}

$null = New-Item -ItemType Directory -Force -Path $OutputDirectory
$capturePath = Join-Path $OutputDirectory 'WinMem.sys'
$deadline = [DateTime]::UtcNow.AddSeconds($WaitSeconds)
Write-Output "Waiting up to $WaitSeconds seconds for the Elysium driver file. Start the loader and press F7 to inject."

while ([DateTime]::UtcNow -lt $deadline) {
    if (Test-Path -LiteralPath $sourcePath -PathType Leaf) {
        try {
            $sourceInfo = Get-Item -LiteralPath $sourcePath -ErrorAction Stop
            if ($sourceInfo.Length -gt 0) {
                Copy-Item -LiteralPath $sourcePath -Destination $capturePath -ErrorAction Stop
                $sourceHash = (Get-FileHash -LiteralPath $sourcePath -Algorithm SHA256 -ErrorAction Stop).Hash
                $captureHash = (Get-FileHash -LiteralPath $capturePath -Algorithm SHA256 -ErrorAction Stop).Hash
                if ($sourceHash -ne $captureHash) {
                    Remove-Item -LiteralPath $capturePath -Force
                    throw 'The copied driver hash does not match the source.'
                }

                $signature = Get-AuthenticodeSignature -LiteralPath $capturePath
                $manifest = [ordered]@{
                    captured_utc = [DateTime]::UtcNow.ToString('o')
                    loader_sha256 = $actualLoaderSha256
                    source_path = $sourcePath
                    length = (Get-Item -LiteralPath $capturePath).Length
                    sha256 = $captureHash.ToLowerInvariant()
                    signature_status = [string]$signature.Status
                    signer = if ($signature.SignerCertificate) { $signature.SignerCertificate.Subject } else { $null }
                }
                $manifestPath = Join-Path $OutputDirectory 'manifest.json'
                [System.IO.File]::WriteAllText($manifestPath, ($manifest | ConvertTo-Json -Depth 3), [System.Text.UTF8Encoding]::new($false))
                Write-Output "Captured driver: $capturePath"
                Write-Output "SHA-256: $($captureHash.ToLowerInvariant())"
                Write-Output "Manifest: $manifestPath"
                return
            }
        } catch {
            if ($_.Exception.Message -notmatch 'hash does not match') {
                Start-Sleep -Milliseconds 100
                continue
            }
            throw
        }
    }
    Start-Sleep -Milliseconds 100
}

throw "WinMem.sys did not appear within $WaitSeconds seconds. No driver file was captured."
