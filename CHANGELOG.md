# Changelog

All notable changes to this project are documented here. The format follows
[Keep a Changelog](https://keepachangelog.com/en/1.1.0/), and the project uses
[Semantic Versioning](https://semver.org/).

## [0.1.0] - 2026-11-28

### Added
- Drawing on every monitor: pen, highlighter, line, arrow, rectangle and ellipse, six colours, sizes 1-60 px.
- Undo / redo, clear, and stop drawing while the drawing stays on screen with clicks passing through.
- Laser pointer with a fading trail, driven by raw mouse input.
- Global hotkeys (configurable in `OpenScreenDraw.ini`), tray icon and menu, optional start with Windows.
- Command-line options `--draw`, `--laser`, `--quit` and `--selftest`.
- End-to-end self-test (19 checks) and an idle footprint measurement script.
- Native build without the C runtime or Windows SDK headers; CI on Windows.
