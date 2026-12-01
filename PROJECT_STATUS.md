# PROJECT STATUS

## Last updated

2026-11-21

## Current milestone

Milestone 1: project setup and desktop foundation.

## Completed

- Functional browser tab/navigation state and address normalization.
- Native C++20 DOM, HTML parser, CSS parser, and URL policy foundation.
- Rust Axum search API with independent-index search, suggestions, health, and crawler controls.
- Python crawler and JSONL indexer with robots.txt checks and canonical URL extraction.
- Functional search, admin, and webmaster web applications.
- Docker Compose, API/crawler container definitions, Nginx routing, and initial PostgreSQL migration.

- Monorepo structure.
- CMake project and presets.
- Qt 6 C++/QML browser executable target.
- Original TORONGO logo asset.
- Dark/light branded startup window.
- Engine bridge identity layer.
- Cross-platform build script stubs.
- Unit test target.
- Windows preset updated to use the no-space `C:\mingw64` compiler.
- Development setup now checks for Qt Declarative/QML explicitly.

## Environment

- CMake 4.4.1
- MinGW c++
- Rust/Cargo
- Node.js 24
- Python 3.14
- Qt 6.8.3 is being installed at `C:\Qt\6.8.3\mingw_64`
- Docker is not installed

## Known limitations

- The browser shell has no network or rendering pipeline yet.
- Address entry is a visual foundation and does not navigate.
- Search has no result backend or index.
- The custom TGE modules remain pending.
- Release installers are pending.
- Qt Declarative/QML is not installed, so the desktop executable cannot yet be configured or launched in this environment.
- The Qt 6.8.3 MinGW runtime reports GCC 13.1.0, while the available C:\mingw64 compiler is GCC 16.1.0. A GCC 13.1-compatible MinGW kit is required to avoid runtime ABI/heaps corruption.

## Latest verification

- Python virtual environment dependencies import successfully: Scrapy, HTTPX, and Beautiful Soup.
- Cargo workspace metadata validates successfully.
- MSVC Build Tools 2022 are installed; compiler found at `C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\VC\Tools\MSVC\14.52.37025\bin\Hostx64\x64\cl.exe`.
- Added `windows-msvc` CMake preset for Qt 6.8.3 MSVC 2022.
- Docker Desktop is registered by winget but its installer log shows it stopped because elevation/UAC was not granted; no Docker executable was found.
- Qt 6.8.3 MSVC core, tools, SVG, translations, and Declarative/QML/Quick components are complete.
- TorongoBrowser.exe builds successfully under the `windows-msvc` Visual Studio 2026 preset.
- Browser and engine CTest suites pass: 2/2 tests.
- Docker Desktop download completed, but the installer requires administrator elevation and exited before installation.
- Qt 6.8.3 MSVC core/tools are installed; Declarative/QML/Quick remains in download/retry state, blocking the final desktop executable build.
- The Windows preset now configures with `C:/mingw64/bin/c++.exe` and builds the identity test target.
- The test executable starts with Qt runtime DLLs on `PATH`, but crashes under the mismatched GCC 16/Qt GCC 13 toolchain pairing.
- Tests-only configure/build command:

```powershell
cmake --preset windows-mingw -DTORONGO_BUILD_BROWSER=OFF
cmake --build build/windows --target torongo_browser_unit_tests
```

## Next commands

Install a matching Qt 6.8.3 MinGW GCC 13.1 kit and Qt Quick/QML components, then run:

```powershell
powershell -ExecutionPolicy Bypass -File scripts/build-windows.ps1
```
