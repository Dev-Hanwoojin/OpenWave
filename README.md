# Openwave

A Serum-style wavetable synthesizer plugin (VST3 / AU / Standalone) built with [JUCE](https://juce.com).

English | [**한국어**](README.ko.md)

![Openwave screenshot](docs/screenshot.png)

## Download

**[⬇ Download the latest Windows installer](https://github.com/Dev-Hanwoojin/OpenWave/releases/latest)**

Installs the VST3 plugin and Standalone app — no DAW or dev tools required. The installer is unsigned, so Windows SmartScreen may warn on first run; click "More info" > "Run anyway".

## Supported OS

| OS | Status |
| --- | --- |
| Windows 10/11 (x64) | Tested — installer above (VST3 + Standalone) |
| macOS | Untested — `AU`/`VST3`/`Standalone` targets are declared in CMake and should build, but no pre-built installer is provided yet; build from source |
| Linux | Not supported |

## Features

- Dual oscillators with Basic Shapes / Custom / Wavetable modes, discrete wavetable frame stepping via WT Pos, and unison
- 16-voice polyphony with Poly / Mono / Legato modes and glide (portamento)
- Two tempo-syncable LFOs with freely drawable custom shapes and a drag-and-drop modulation matrix
- ADSR envelope with per-segment drawable curve shaping
- Global filter, distortion, and reverb

## Building

Requires CMake 3.22+ and a C++17 compiler. JUCE is fetched automatically via `FetchContent` on first configure — no manual JUCE install needed.

```bash
git clone <this-repo-url>
cd Openwave
cmake -S . -B build
cmake --build build --config Release
```

Build artifacts (VST3 / AU / Standalone) are placed under `build/Openwave_artefacts/`.

## License

Openwave is licensed under the **GNU General Public License v3.0** — see [LICENSE](LICENSE).

This project depends on:
- [JUCE](https://juce.com) (GPLv3 / commercial dual license)
- The [VST3 SDK](https://github.com/steinberg/vst3sdk) (GPLv3 / Steinberg commercial license)

VST is a trademark of Steinberg Media Technologies GmbH, registered in Europe and other countries.
