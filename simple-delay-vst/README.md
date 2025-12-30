# Simple Delay / Echo VST Plugin

## Overview

The Simple Delay / Echo VST Plugin is a minimal, stable, low-latency audio effect designed for real-time use in Ableton Live. This plugin provides essential delay and echo functionality, allowing users to enhance their audio tracks with adjustable parameters.

## Parameters

The plugin features the following adjustable parameters:

1. **Delay Time**: Controls the time delay of the audio signal, ranging from 1 ms to 2000 ms.
2. **Feedback**: Adjusts the amount of feedback applied to the delayed signal, with a range of 0.0 to 0.95.
3. **Mix (Dry/Wet)**: Balances the mix between the dry (original) and wet (delayed) signals, ranging from 0.0 to 1.0.
4. **Output Gain**: Adjusts the output level of the processed signal, with a range from -12 dB to +6 dB.

All parameters are automatable and designed for smooth transitions without zipper noise.

## Build Instructions

To build the plugin, follow these steps:

1. Ensure you have the latest version of JUCE installed.
2. Open a terminal and navigate to the project directory.
3. Run the following command to generate the build files:
   ```
   cmake -B build
   ```
4. Navigate to the build directory:
   ```
   cd build
   ```
5. Build the project:
   ```
   cmake --build .
   ```

## Known Limitations

- The plugin does not support tempo-sync or modulation features.
- There are no filters or preset browser functionalities included.
- Custom skins are not implemented; the plugin uses JUCE's default UI components.

## License

This project is licensed under the MIT License. See the LICENSE file for more details.