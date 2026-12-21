# Changelog

All notable changes to this project will be documented in this file.

## [1.0.0] - 2026-12-21

### Added
- Native macOS OBS Studio C plugin (`jimwas-hotkey-privacy.plugin`) built with CMake.
- Global frontend hotkey `jimwas_privacy.toggle` (**Toggle macOS Screen Capture Privacy**).
- All-scenes visibility toggle for `screen_capture`, `display_capture`, and `window_capture` sources.
- Persistent hotkey saving/loading via `obs_frontend_add_save_callback`.
- English localization file (`data/locale/en-US.ini`).
- Automatic macOS build support using local `obs-studio` headers, Homebrew `simde`, and `/Applications/OBS.app` runtime frameworks, with fallback to standard `find_package()`.
- Documentation (`DOCUMENTATION.md`), README (`README.md`), and changelog (`CHANGELOG.md`).

### Fixed
- Added `LIBRARY DESTINATION` in `CMakeLists.txt` so `cmake --install` places the macOS `MODULE` `.plugin` bundle into `~/Library/Application Support/obs-studio/plugins/` instead of `/usr/local/lib/`.
