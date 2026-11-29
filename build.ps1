Set-ExecutionPolicy Bypass -Scope Process;
Set-Location $PSScriptRoot;
New-Item -Path "build" -Type Directory;
[String] $buildPath = $PSScriptRoot + "build";
cmake.exe -S $PSScriptRoot --build $buildPath --target all --config Release