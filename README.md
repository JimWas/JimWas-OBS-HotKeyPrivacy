# JimWas OBS HotKey Privacy

A lightweight macOS OBS Studio C plugin that registers a global hotkey to toggle visibility of all macOS screen capture (`screen_capture`, `display_capture`, `window_capture`) and webcam / video capture device (`macos-avcapture`, `macos-avcapture-fast`, `av_capture_input`, `av_capture_input_v2`) sources across every scene, and mute/unmute all microphones (`coreaudio_input_capture`, including Mic/Aux).

## Project Structure

```text
.
├── CMakeLists.txt
├── CHANGELOG.md
├── DOCUMENTATION.md
├── data/
│   └── locale/
│       └── en-US.ini
└── src/
    └── plugin-main.c
```

## Requirements (macOS)

- **OBS Studio** installed at `/Applications/OBS.app` (built & tested with OBS Studio 33.0.3 on Apple Silicon `arm64`)
- **Xcode Command Line Tools** (`clang`)
- **CMake** (`brew install cmake`)
- **SIMDe** (`brew install simde`)

## Build & Install (macOS)

1. Fetch the matching OBS Studio headers (replace `33.0.3` with your installed OBS version if different):
   ```bash
   mkdir -p deps
   git clone --depth 1 --branch 33.0.3 --filter=blob:none --sparse \
     https://github.com/obsproject/obs-studio.git deps/obs-studio
   git -C deps/obs-studio sparse-checkout set libobs frontend/api
   ```

2. Ensure `deps/obs-generated/obsconfig.h` exists (see [DOCUMENTATION.md](DOCUMENTATION.md) for details).

3. Configure, build, and install:
   ```bash
   cmake -B build -DCMAKE_BUILD_TYPE=Release
   cmake --build build
   cmake --install build
   ```
   *(If Homebrew is not on your `PATH`, use `/opt/homebrew/bin/cmake`.)*

This installs `jimwas-hotkey-privacy.plugin` into:

```text
~/Library/Application Support/obs-studio/plugins/
```

Restart OBS Studio after installing.

## Usage

1. Open **OBS Studio → Settings → Hotkeys**.
2. Find **Toggle macOS Screen Capture Privacy**.
3. Assign your preferred keyboard shortcut and click **Apply**.
4. Press the hotkey anytime to hide or restore all macOS screen, display, and window capture sources across all scenes.

> **Tip:** Place a "BRB / Privacy" image or color source behind your Screen Capture source so viewers see it cleanly when privacy mode is enabled.

## Documentation & Changelog

- See [DOCUMENTATION.md](DOCUMENTATION.md) for technical details on how the plugin works.
- See [CHANGELOG.md](CHANGELOG.md) for release notes.
