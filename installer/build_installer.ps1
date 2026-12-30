# Builds the program (Release) and its installer. Result: dist\StudentPoints_Setup.exe
$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
Set-Location $root

# ---------- Creator and organization from author.h ----------
$header = Get-Content 'author.h' -Raw
function Get-Setting($name) {
    if ($header -notmatch ('#define\s+' + $name + '\s+"([^"]*)"')) { throw "$name was not found in author.h." }
    return $Matches[1]
}
$author = Get-Setting 'AUTHOR_NAME'
if ($author -eq 'Your_name Your_surname') { throw 'Write your name and surname in author.h first (AUTHOR_NAME).' }
if ($author -notmatch '^[A-Za-z''-]+ [A-Za-z''-]+$') { throw 'AUTHOR_NAME in author.h must be a name and a surname in English letters, separated by one space.' }
$authorFolder = $author -replace ' ', '_'

# ---------- Program ----------
$programFilesX86 = ${env:ProgramFiles(x86)}
$vswhere = Join-Path $programFilesX86 'Microsoft Visual Studio\Installer\vswhere.exe'
if (-not (Test-Path $vswhere)) { throw 'Visual Studio was not found. Install Visual Studio 2022 with "Desktop development with C++".' }
$component = 'Microsoft.VisualStudio.Component.VC.CLI.Support'
$vs = & $vswhere -latest -products '*' -requires $component -property installationPath
if (-not $vs) { throw 'C++/CLI support was not found. In Visual Studio Installer choose Modify > Individual components > "C++/CLI support".' }
$version = & $vswhere -latest -products '*' -requires $component -property installationVersion
$toolsets = @{ '16' = 'v142'; '17' = 'v143'; '18' = 'v145' }
$toolset = $toolsets[$version.Split('.')[0]]
if (-not $toolset) { throw "Visual Studio version $version is not supported by this script." }

& (Join-Path $vs 'MSBuild\Current\Bin\MSBuild.exe') 'StudentPoints.sln' /m /nologo /v:minimal /t:Rebuild `
    /p:Configuration=Release /p:Platform=x64 "/p:PlatformToolset=$toolset"
if ($LASTEXITCODE -ne 0) { throw 'The program was not built, see the errors above.' }

# ---------- Files to install ----------
$files = Join-Path $root 'dist\files'
if (Test-Path 'dist') { Remove-Item 'dist' -Recurse -Force }
New-Item $files -ItemType Directory | Out-Null
Copy-Item 'bin\Release\StudentPoints.exe', 'Students.txt' $files

# C++ runtime, so the program also works on computers without Visual Studio
$runtime = Get-ChildItem (Join-Path $vs 'VC\Redist\MSVC\*\x64\Microsoft.VC14?.CRT') -Directory |
    Sort-Object { [version]$_.Parent.Parent.Name } | Select-Object -Last 1
if (-not $runtime) { throw 'The C++ runtime files were not found in Visual Studio.' }
foreach ($dll in 'msvcp140.dll', 'vcruntime140.dll', 'vcruntime140_1.dll') {
    Copy-Item (Join-Path $runtime.FullName $dll) $files
}

# ---------- Installer ----------
$makensis = Join-Path $programFilesX86 'NSIS\makensis.exe'
if (-not (Test-Path $makensis)) { throw 'NSIS was not found. Install it from https://nsis.sourceforge.io or with: winget install NSIS.NSIS' }
$output = Join-Path $root 'dist\StudentPoints_Setup.exe'
& $makensis /V2 "/DAUTHOR_NAME=$author" "/DAUTHOR_FOLDER=$authorFolder" `
    "/DORGANIZATION=$(Get-Setting 'ORGANIZATION')" "/DPROGRAM_NAME=$(Get-Setting 'PROGRAM_NAME')" `
    "/DPROGRAM_VERSION=$(Get-Setting 'PROGRAM_VERSION')" "/DOUTPUT_FILE=$output" 'installer\setup.nsi'
if ($LASTEXITCODE -ne 0) { throw 'The installer was not built, see the errors above.' }

Write-Host "Done: $output"
Write-Host "It installs the program to C:\Program Files\$(Get-Setting 'ORGANIZATION')\$authorFolder"
