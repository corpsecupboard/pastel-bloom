# Pastel Bloom — JUCE VST3 effect starter

A Windows VST3 audio-effect starter: reverse-buffer bloom, envelope gate, sputter/chop and soft saturation, with a matte-black / pastel-pink interface.

## Build
1. Install Visual Studio 2022 with **Desktop development with C++**.
2. Download JUCE 7 or JUCE 8 and keep it outside this folder.
3. Configure with CMake, providing the JUCE folder:
   `cmake -S . -B build -DJUCE_DIR="C:/path/to/JUCE"`
4. Build:
   `cmake --build build --config Release`
5. The VST3 is produced under `build/PastelBloom_artefacts/Release/VST3/`.

This is source code, not a precompiled plugin. It needs JUCE and a C++ build environment.

## Controls
- Bloom: level of the reversed swell layer.
- Reverse: length of the captured reverse phrase.
- Gate: envelope threshold/closing strength.
- Sputter: irregular rhythmic chopping.
- Fuzz: saturation/drive.
- Mix: dry/wet.
- Output: post-effect level.

## DSP note
This is a deliberately compact prototype, not a finished commercial DSP design. The reverse engine uses a rolling capture buffer and is intended as a starting point for refinement. For production use, improve the capture scheduler (block-safe segment boundaries), add parameter smoothing, oversampling for fuzz, stereo-link options, denormal-safe filters, and proper automated DSP tests.
