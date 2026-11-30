param(
    [Parameter(Mandatory)][string]$BitBios,
    [Parameter(Mandatory)][string]$UmcBios,
    [string]$GhidraHome = "$env:LOCALAPPDATA/Programs/Ghidra/ghidra_12.1.2_PUBLIC",
    [string]$JavaHome = $env:JAVA_HOME,
    [string]$OutputDirectory = (Join-Path $PSScriptRoot 'project')
)

$ErrorActionPreference = 'Stop'
$ghidra = (Resolve-Path -LiteralPath $GhidraHome).Path
if (-not $JavaHome) {
    $jdk = Get-ChildItem (Join-Path (Split-Path -Parent $ghidra) 'java') -Directory -ErrorAction SilentlyContinue |
        Sort-Object Name -Descending | Select-Object -First 1
    if (-not $jdk) { throw 'Set -JavaHome to the JDK used by Ghidra.' }
    $JavaHome = $jdk.FullName
}
$java = (Resolve-Path -LiteralPath (Join-Path $JavaHome 'bin/java.exe')).Path
$utility = (Resolve-Path -LiteralPath (Join-Path $ghidra 'Ghidra/Framework/Utility/lib/Utility.jar')).Path
$vm = Get-Content -LiteralPath (Join-Path $ghidra 'support/launch.properties') |
    ForEach-Object { if ($_ -match '^VMARGS(?:_WINDOWS)?=(.*)$') { $Matches[1] } }

$inputs = [ordered]@{
    'BIT.bin' = @($BitBios, '4e9dfbfe916ca485530ef4221593ab68738e2217')
    'UMC.bin' = @($UmcBios, 'ea449dc607601f9a68d855ad6ab53800d2e99297')
}
foreach ($name in $inputs.Keys) {
    $inputPath, $expectedHash = $inputs[$name]
    $hash = Get-FileHash -LiteralPath $inputPath -Algorithm SHA1
    if ($hash.Hash -ne $expectedHash) { throw "Unexpected SHA-1 for $inputPath (expected $name)." }
}

$outputPath = $ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($OutputDirectory)
if (Test-Path -LiteralPath $outputPath) {
    throw "Output path already exists. Choose a new -OutputDirectory to preserve the existing project: $outputPath"
}
$repo = (Resolve-Path -LiteralPath (Join-Path $PSScriptRoot '../..')).Path
$build = Join-Path $repo 'build'
New-Item -ItemType Directory -Force -Path $build | Out-Null
$work = (New-Item -ItemType Directory -Path (Join-Path $build ('gamate-bios-' + [guid]::NewGuid().ToString('N')))).FullName
try {
    $stagedProject = (New-Item -ItemType Directory -Path (Join-Path $work 'project')).FullName
    $romPaths = foreach ($name in $inputs.Keys) {
        $stagedRom = Join-Path $work $name
        Copy-Item -LiteralPath $inputs[$name][0] -Destination $stagedRom
        $stagedRom
    }

    $log = Join-Path $work 'headless.log'
    & $java @vm "-Dapplication.settingsdir=$work/settings" "-Dapplication.cachedir=$work/cache" `
        "-Dapplication.tempdir=$work/temp" "-Djava.io.tmpdir=$work" -cp $utility `
        ghidra.Ghidra ghidra.app.util.headless.AnalyzeHeadless $stagedProject Gamate-BIOS `
        -import @romPaths -loader BinaryLoader -loader-baseAddr 0xF000 -processor 6502:LE:16:default `
        -scriptPath $PSScriptRoot -preScript AnalyzeGamATE.java -postScript MarkBiosApi.java `
        -postScript DumpListings.java $stagedProject -log $log -scriptlog (Join-Path $work 'scripts.log') |
        Select-String 'ERROR|WARN|Save succeeded'
    if ($LASTEXITCODE -ne 0 -or (Select-String -Quiet -LiteralPath $log -Pattern '\bERROR\s+\(')) {
        throw 'Ghidra reported an import, analysis, or export failure.'
    }
    foreach ($name in $inputs.Keys) {
        $listing = Join-Path $stagedProject "$name.c.txt"
        $entries = Select-String -LiteralPath $listing -Pattern '^f0(0[0369cf]|1[258be]|2[147ad]|3[036]) BIOS_'
        if ($entries.Count -ne 19) { throw "Expected 19 BIOS entries in $listing." }
    }
    if (Test-Path -LiteralPath $outputPath) { throw "Output path appeared during import: $outputPath" }
    Move-Item -LiteralPath $stagedProject -Destination $outputPath
    Write-Output (Join-Path $outputPath 'Gamate-BIOS.gpr')
}
catch {
    Write-Warning $_.Exception.Message
    throw
}
finally {
    $resolved = Get-Item -LiteralPath $work -Force
    if ($resolved.FullName -eq $work -and $resolved.Parent.FullName -eq $build -and
        -not ($resolved.Attributes -band [IO.FileAttributes]::ReparsePoint)) {
        Remove-Item -LiteralPath $resolved.FullName -Recurse -Force
    }
}
