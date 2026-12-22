# Run using PowerShell 7 with the same MSVC/xmake toolchain used for Bare Frontier.
[CmdletBinding()]
param([string]$ProjectRoot = 'C:\Projects\Starfield\BareFrontier')
$ErrorActionPreference = 'Stop'
$PSNativeCommandUseErrorActionPreference = $false
$root = (Resolve-Path -LiteralPath $ProjectRoot).Path
$source = Join-Path $root 'src\main.cpp'
$header = Join-Path $root 'src\ChargenFooterCompatibility.h'
$test = Join-Path $root 'tests\footer_compatibility_test.cpp'
$common = Join-Path $root 'lib\commonlibsf\xmake.lua'
$dll = Join-Path $root 'build\windows\x64\releasedbg\BareFrontier.dll'
foreach ($file in @($source, $header, $test, $common, (Join-Path $root 'src\Preferences.h'), (Join-Path $root 'src\ClothingCompatibility.h'), (Join-Path $root 'xmake.lua'))) {
    if (!(Test-Path -LiteralPath $file -PathType Leaf)) {
        throw "Missing required project file: $file"
    }
}
if (!(Select-String -LiteralPath $source -SimpleMatch 'Bare Frontier v0.1.9 loading' -Quiet)) {
    throw 'The v0.1.9 release source overlay has not been applied to this project.'
}
if (!(Get-Command xmake -ErrorAction SilentlyContinue)) {
    throw 'xmake not found in PATH. Use the same environment as the original Bare Frontier build.'
}

# Preserve any existing build output before xmake can overwrite it.
if (Test-Path -LiteralPath $dll -PathType Leaf) {
    $oldHash = (Get-FileHash -LiteralPath $dll -Algorithm SHA256).Hash
    $backupDir = Join-Path $root 'diagnostic-backups'
    New-Item -ItemType Directory -Force -Path $backupDir | Out-Null
    $backup = Join-Path $backupDir "BareFrontier-$oldHash.dll"
    if (!(Test-Path -LiteralPath $backup)) { Copy-Item -LiteralPath $dll -Destination $backup }
    if ((Get-FileHash -LiteralPath $backup -Algorithm SHA256).Hash -ne $oldHash) {
        throw "Existing backup does not match original build: $backup"
    }
    Write-Host "Preserved previous DLL: $backup"
}
Push-Location $root
try {
    & xmake f -p windows -a x64 -m releasedbg -y
    if ($LASTEXITCODE -ne 0) { throw "xmake configuration failed: $LASTEXITCODE" }
    & xmake build -y BareFrontierFooterTests
    if ($LASTEXITCODE -ne 0) { throw "Footer test compilation failed: $LASTEXITCODE" }
    & xmake run BareFrontierFooterTests
    if ($LASTEXITCODE -ne 0) { throw "Footer regression failed: $LASTEXITCODE" }
    & xmake build -y BareFrontier
    if ($LASTEXITCODE -ne 0) { throw "Bare Frontier build failed: $LASTEXITCODE" }
    if (!(Test-Path -LiteralPath $dll -PathType Leaf)) { throw "Expected DLL missing: $dll" }
    $hash = (Get-FileHash -LiteralPath $dll -Algorithm SHA256).Hash
    $expectedOldHash = '28C7A57D37194ABB365F597FACB0BDAA04F8589BD0A3CBB0286F0345C87C0308'
    if ($hash -eq $expectedOldHash -or $hash -eq '665B27173245256F5742B1EEC50FB26D5F0912C7836778E7658A23208C3E42C9') { throw 'Output is still an older Bare Frontier DLL, not the v0.1.9 build.' }
    Write-Host "Built release candidate DLL: $dll"
    Write-Host "SHA256: $hash"
    Get-Item -LiteralPath $dll | Select-Object Name, Length, LastWriteTime, FullName
} finally {
    Pop-Location
}
