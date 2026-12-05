$ErrorActionPreference = 'Stop'

$projectRoot = Split-Path -Parent $PSScriptRoot
$compiler = Join-Path ([System.Runtime.InteropServices.RuntimeEnvironment]::GetRuntimeDirectory()) 'csc.exe'
if (-not (Test-Path -LiteralPath $compiler -PathType Leaf)) {
    $compiler = Join-Path $env:WINDIR 'Microsoft.NET\Framework\v4.0.30319\csc.exe'
}
if (-not (Test-Path -LiteralPath $compiler -PathType Leaf)) {
    throw '.NET Framework 4.x C# compiler not found.'
}

$work = Join-Path $projectRoot ('build/gamate-launcher-' + [Guid]::NewGuid().ToString('N'))
$stagedExe = Join-Path $work 'GamateLauncher.exe'
$destination = Join-Path $projectRoot 'dist/gamate-launcher'
$releaseExe = Join-Path $destination 'GamateLauncher.exe'
$manifest = Join-Path $PSScriptRoot 'app.manifest'
$source = Join-Path $PSScriptRoot 'GamateLauncher.cs'

try {
    [void][IO.Directory]::CreateDirectory($work)
    & $compiler /nologo /target:winexe /platform:anycpu /optimize+ /codepage:65001 /warnaserror+ `
        /reference:System.Drawing.dll /reference:System.Windows.Forms.dll /reference:System.Xml.Linq.dll `
        "/win32manifest:$manifest" "/out:$stagedExe" $source
    if ($LASTEXITCODE -ne 0) {
        throw "Gamate Launcher compilation failed (exit code $LASTEXITCODE)."
    }

    [void][IO.Directory]::CreateDirectory($destination)
    [IO.File]::Copy($stagedExe, $releaseExe, $true)
    Write-Output $releaseExe
} catch {
    [Console]::Error.WriteLine($_.Exception.Message)
    throw
} finally {
    if (Test-Path -LiteralPath $work -PathType Container) {
        [IO.File]::Delete($stagedExe)
        [IO.Directory]::Delete($work)
    }
}
