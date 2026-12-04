# D.A PRODUCTION UNDERTOW — VORTEX

UNDERTOW takes a short slice of recent audio and reads it backward in the
lead-in to the next quarter-note beat. The reverse layer swells and fades
at the edges. The effect uses buffered history with zero reported latency.
It needs enough preceding audio for the selected window, especially after
starting, seeking or crossing a loop boundary. Use on mono or stereo tracks.

- **Pull** changes the shape from a linear swell to a sharper late pull.
- **Length** sets the window between 1/8 and 7/8 of one quarter-note beat.
  Window size is selected at the start of each swell.
- **Mix** sets the wet blend within the swell. Outside it the signal is dry.
- **Active** toggles bypass. Click the preset name to open the five-category
  menu with 50 factory presets. Edited values display Custom.
- Drag, double-click to reset, or use the percentage field. Knobs are host
  automatable and their state saves with the DAW session.

The plugin uses host beat position and tempo when available. It uses a
120 BPM fallback when the host does not provide tempo and an internal beat
counter when position is unavailable. The supported synchronization range
is 40–360 BPM. A transport stop cancels the reverse playback.

## Build with GitHub Actions

Copy the extracted project to the root of your GitHub repository, including
the hidden `.github/workflows/build.yml`. A push triggers **Build UNDERTOW**.
The workflow builds Windows x64 VST3 and macOS universal VST3/AU, runs
the DSP checks and uploads platform ZIPs for download.

## Local build

Install Git, CMake 3.22+ and a native C++ toolchain. On Windows use
Visual Studio 2022 and Desktop development with C++.

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

On macOS use Xcode with the command line tools.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release '-DCMAKE_OSX_ARCHITECTURES=arm64;x86_64' -DCMAKE_OSX_DEPLOYMENT_TARGET=11.0
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

Bundles are in `build/Undertow_artefacts/Release`. For a dependency-free DSP
test build, configure a separate build directory with `-DUNDERTOW_DSP_ONLY=ON`.

## Release handoff

The Design folder contains the approved reference and source atlas. The
Assets folder contains six embedded PNG textures. Check transport stop,
loop wraps, seeking, tempo changes, offline render, knob automation and
state recall in your target hosts. Audition the factory bank before release.
Commercial distribution requires your applicable JUCE licence and release
signing credentials.
