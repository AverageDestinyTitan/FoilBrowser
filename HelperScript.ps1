Set-ExecutionPolicy Bypass -Scope Process;
Set-Location $PSScriptRoot;

[String] $deployPrefix = "\deploy_";

[String] $dateToday = Get-Date -Format "yyyymmdd";

[String] $resultName = $deployPrefix + $dateToday;

New-Item -Path $resultName -Type Directory;

[String]$resultPath = $PSScriptRoot + $deployPrefix + $dateToday
[String]$exepath = $PSScriptRoot + "\FoilBrowser.exe";

Copy-Item  $exepath -Destination $resultPath;

cd $resultPath;

#windeployqt.exe --qmldir .. --release --no-compiler-runtime --no-translations FoilBrowser.exe;