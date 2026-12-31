# Documentation

## How It Works

**JimWas OBS HotKey Privacy** is a native macOS C plugin for OBS Studio that lets you hide or show all macOS screen capture sources across every scene with a single global keyboard shortcut.

> **macOS Privacy Note:** Third-party OBS plugins cannot programmatically toggle macOS System Settings Screen Recording permissions (TCC). Instead, this plugin toggles the visibility of your capture sources inside OBS immediately, keeping your stream and recording running smoothly.

### Architecture

1. **Module Lifecycle (`obs_module_load` / `obs_module_unload`)**
   - On load, the plugin registers a frontend hotkey (`jimwas_privacy.toggle`) using `obs_hotkey_register_frontend`.
   - It registers a save/load callback with `obs_frontend_add_save_callback` so your assigned keybinding persists across OBS restarts.
   - On unload, it unregisters the save callback and hotkey cleanly.

2. **Targeted Source IDs**
   When triggered, the plugin checks each scene item's source ID against macOS screen and video capture sources:
   - `screen_capture` — macOS ScreenCaptureKit source (`macOS Screen Capture`)
   - `display_capture` — Legacy Display Capture
   - `window_capture` — Legacy Window Capture
   - `macos-avcapture` / `macos-avcapture-fast` — macOS Video Capture Device (AVCapture)
   - `av_capture_input` / `av_capture_input_v2` — Legacy macOS Video Capture Device
   - `coreaudio_input_capture` — macOS Microphones (Mic/Aux & Audio Input Capture, muted/unmuted via `obs_source_set_muted`)

3. **All-Scenes Visibility Toggle**
   - Pressing the hotkey flips the internal `privacy_enabled` boolean.
   - `apply_privacy_to_all_scenes()` fetches all scenes via `obs_frontend_get_scenes()`, enumerates every scene item with `obs_scene_enum_items()`, and calls `obs_sceneitem_set_visible(item, !hide)` on matching sources.
   - Updating all scenes prevents accidentally exposing your screen if you switch scenes while privacy mode is enabled.

4. **Localization**
   - The hotkey display name (`Toggle macOS Screen Capture Privacy`) is loaded from `data/locale/en-US.ini` via `obs_module_text("PrivacyHotkey.Toggle")`.

## Build Architecture

When building locally on macOS against an installed `/Applications/OBS.app`, [CMakeLists.txt](CMakeLists.txt) automatically uses:
- Headers from `deps/obs-studio/` (`libobs` and `frontend/api`)
- Minimal generated config header from `deps/obs-generated/obsconfig.h`
- `simde` headers from `/opt/homebrew/include`
- Runtime libraries from `/Applications/OBS.app/Contents/Frameworks/libobs.framework/libobs` and `obs-frontend-api.dylib`

If those local paths are not present, CMake falls back to standard `find_package(libobs)` and `find_package(obs-frontend-api)` for full OBS SDK environments.

## Bundle Layout

The build outputs a macOS `.plugin` bundle:

```text
jimwas-hotkey-privacy.plugin/
└── Contents/
    ├── Info.plist
    ├── MacOS/
    │   └── jimwas-hotkey-privacy
    └── Resources/
        └── locale/
            └── en-US.ini
```

## Troubleshooting

- **Hotkey does not appear in Settings → Hotkeys:** Confirm `jimwas-hotkey-privacy.plugin` is located in `~/Library/Application Support/obs-studio/plugins/` and restart OBS Studio.
- **Check OBS logs:** Open **Help → Log Files → View Current Log** and search for `[jimwas-hotkey-privacy]` to verify the plugin loaded and logged privacy toggle events.
- **Source not hiding:** Ensure your capture source is one of `screen_capture`, `display_capture`, or `window_capture`.
