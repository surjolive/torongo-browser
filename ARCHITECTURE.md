# TORONGO Architecture

## System boundary

TORONGO is a modular monorepo containing a custom browser engine, desktop browser shell, independent search pipeline, and administrative services. The browser does not embed Chromium, Electron, CEF, WebView2, or Qt WebEngine.

## Milestone 1 foundation

- `apps/browser`: Qt 6/QML desktop application shell.
- `engine/*`: reserved for the native TGE implementation.
- `search/*`: crawler, indexing, ranking, query, and suggestion components.
- `services/*`: Rust service boundaries.
- `shared/*`: protocol, schema, and utility contracts.
- `infrastructure/*`: deployment and database assets.

## Browser pipeline

The intended TGE pipeline is:

`URL -> Network -> HTML Parser -> DOM -> CSS Processing -> Layout -> Paint -> Compositing -> Display`

The first implementation milestone establishes build, branding, platform, and Qt module boundaries. Rendering functionality is implemented incrementally in subsequent milestones and is not claimed in Milestone 1.

## Desktop boundary

Qt 6/QML provides application chrome and platform integration only. Native C++20 browser-engine code will remain in `engine/` and will not be replaced by a third-party rendering API.

## Search boundary

The Rust API will use Tantivy and PostgreSQL. Search results are exclusively sourced from TORONGO's crawl and index pipeline. No external web-search provider is used as a production primary result provider.

## Security boundary

The architecture separates UI, network, parsing, JavaScript, storage, and privileged operations. Future process isolation and sandbox boundaries must retain the custom engine; security controls must not be bypassed for compatibility.
