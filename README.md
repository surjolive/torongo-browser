# TORONGO

TORONGO is an independent browser and search ecosystem. Its desktop browser uses a Qt 6/QML application shell and a planned native C++20 TORONGO ENGINE, not Chromium or another third-party browser rendering engine.

## Tagline

Browse Freely. Search Independently.

## Repository layout

- `apps/browser`: desktop browser
- `apps/search-web`: search website
- `apps/admin`: administrator dashboard
- `apps/webmaster`: webmaster dashboard
- `engine`: native browser engine
- `search`: crawler, parser, indexer, ranking, and query
- `services`: Rust/Axum service boundaries
- `shared`: cross-component contracts
- `infrastructure`: containers, migrations, monitoring, deployment
- `tests`: cross-module tests

## Running implemented services

- Search website: <http://127.0.0.1:3001>
- Admin dashboard: <http://127.0.0.1:3002>
- Webmaster dashboard: <http://127.0.0.1:3003>
- Search/Admin API: <http://127.0.0.1:8080>

The search index is currently empty; it contains only documents produced by the crawler/indexer. No external search provider is used.

When running with Docker Compose, set `POSTGRES_PASSWORD` in the environment first; the database service will not start with an unset password.

## Windows setup

1. Install CMake and MinGW.
2. Install Qt 6.8.3 MinGW at `C:\Qt\6.8.3\mingw_64`, including Qt Quick and Qt Declarative/QML.
3. Use a MinGW compiler compatible with the installed Qt build (Qt 6.8.3 MinGW is commonly paired with GCC 13.1). If the compiler is at `C:\mingw64`, the preset uses it directly.
3. Run:

```powershell
cmake --preset windows-mingw
cmake --build --preset windows-mingw
ctest --test-dir build/windows --output-on-failure
```

Run the executable from `build/windows/apps/browser/TorongoBrowser.exe`.
