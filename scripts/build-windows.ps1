$ErrorActionPreference = "Stop"

& "$PSScriptRoot\setup-development.ps1"
cmake --preset windows-mingw
if ($LASTEXITCODE -ne 0) { throw "CMake configure failed." }

cmake --build --preset windows-mingw
if ($LASTEXITCODE -ne 0) { throw "Browser build failed." }

ctest --test-dir build/windows --output-on-failure
