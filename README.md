# Openwave

A Serum-style wavetable synthesizer plugin (VST3 / AU / Standalone) built from scratch with [JUCE](https://juce.com).

![Openwave screenshot](docs/screenshot.png)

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
