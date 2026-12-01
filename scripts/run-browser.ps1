$executable = Join-Path $PSScriptRoot "..\build\windows\apps\browser\TorongoBrowser.exe"
if (-not (Test-Path $executable)) {
    throw "Torongo Browser is not built. Run scripts\build-windows.ps1 first."
}
& $executable
