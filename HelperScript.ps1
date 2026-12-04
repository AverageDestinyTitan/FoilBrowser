Set-ExecutionPolicy Bypass -Scope Process;
Set-Location $PSScriptRoot;

[String] $deployPrefix = "\deploy_";

[String] $dateToday = Get-Date -Format "yyyyMMdd";

[String] $resultName = $deployPrefix + $dateToday;

New-Item -Path $PSScriptRoot -Name $resultName -ItemType Directory;

[String]$resultPath = $PSScriptRoot + $resultName;
[String]$exepath = $PSScriptRoot + "\FoilBrowser.exe";

Copy-Item  $exepath -Destination $resultPath;

cd $resultPath;

windeployqt.exe --qmldir .. --release --no-compiler-runtime --no-translations FoilBrowser.exe;