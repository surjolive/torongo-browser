$ErrorActionPreference = "Stop"

Write-Host "TORONGO development environment check"

$required = @("cmake", "ninja", "cargo", "rustc", "python", "node", "npm")
$missing = @()
foreach ($tool in $required) {
    if (-not (Get-Command $tool -ErrorAction SilentlyContinue)) {
        $missing += $tool
    }
}

$compiler = Get-Command "C:\mingw64\bin\c++.exe" -ErrorAction SilentlyContinue
if (-not $compiler) {
    $compiler = Get-Command "c++" -ErrorAction SilentlyContinue
}
if (-not $compiler) {
    $missing += "c++"
}

if ($missing.Count -gt 0) {
    throw "Missing required tools: $($missing -join ', ')"
}

if (-not (Test-Path "C:\Qt\6.8.3\mingw_64\bin\qmake.exe")) {
    throw "Qt 6.8.3 is missing. Install it with: aqt install-qt windows desktop 6.8.3 win64_mingw -O C:\Qt"
}

$qmlConfig = Get-ChildItem "C:\Qt\6.8.3\mingw_64\lib\cmake" -Filter "Qt6QmlConfig.cmake" -Recurse -ErrorAction SilentlyContinue
if (-not $qmlConfig) {
    throw "Qt Declarative/QML is missing. Install Qt 6.8.3 components Qt 5 Compatibility APIs and Qt Quick with the MinGW kit."
}

Write-Host "Development dependencies detected."
