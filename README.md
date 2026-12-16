# FPS Counter For Geode

A lightweight Geode mod that displays the game's measured frames per second in the top-left corner. It updates twice per second and appears in menus and gameplay.

The counter measures actual frame cadence rather than showing the configured FPS limit. It uses Geode and Cocos2d APIs with a standard C++ steady clock, without platform-specific code.

## Supported platforms

The mod is configured for Windows, Android, macOS, and iOS, matching Geode's supported Geometry Dash targets.

## Build

Install the Geode SDK and CMake, then set `GEODE_SDK` to the SDK directory:

```sh
export GEODE_SDK=/path/to/Geode
cmake -B build -S .
cmake --build build --config Release
```

Geode's CMake integration packages the built mod. Install the resulting `.geode` file with Geode.

## Automated platform builds

GitHub Actions builds Windows, macOS, iOS, Android 32-bit, and Android 64-bit packages on pushes to `main` and on manual runs. The **Build Geode Mod** workflow combines these into a single `.geode` artifact.

## Setting

Use the **Enabled** setting in Geode's mod settings to show or hide the counter.
