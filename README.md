# Null Delay

A delay for Ableton Live and other hosts (AU, VST3, or on its own).

Each repeat is a blade of light, and it flares at the moment you hear it. Drag the picture sideways for time, and up or down for feedback.

| Control | What it does |
| --- | --- |
| Time | The gap between repeats: 1 ms to 2 seconds, or a beat length when Sync to tempo is on |
| Feedback | How many repeats, up to 95% |
| Dark | Each repeat loses a little more top |
| Wear | A tape machine that needs a service: the pitch wanders and loud sounds squash |
| Mix | Dry against wet |
| Output | Level, from -12 to +6 dB |
| Ping pong | Repeats swap sides, starting on the left |

Moving Time by a small amount bends the pitch, as tape does. A big jump fades across instead.

## Build it

```bash
git clone --recurse-submodules https://github.com/richardichogan/null-delay.git
cd null-delay
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

On a Mac this also copies the plug-in into your own plug-ins folder.

To measure the sound, build and run the tests:

```bash
cmake --build build --target DelayEngineTest && ./build/DelayEngineTest
```

## Status

Beta. Version 1.1 has a new sound engine and a new window. Its settings are not the same as in version 1.0, so songs made with that one will sound different.

The window uses the Hanken Grotesk typeface, under the SIL Open Font License (`Source/look/fonts/LICENSE`). The other documents in this repository describe version 1.0.
