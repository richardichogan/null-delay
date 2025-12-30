# Simple Delay VST Plugin

A minimal, stable, low-latency delay/echo audio effect plugin compatible with **Ableton Live** and other VST3/AU hosts.

## Features

### Parameters

All parameters are **automatable** and support smooth transitions (no zipper noise):

1. **Delay Time**
   - Range: 1 ms – 2000 ms
   - Fractional delay with linear interpolation
   - Smooth parameter changes

2. **Feedback**
   - Range: 0.0 – 0.95
   - Clamped to prevent runaway feedback

3. **Mix (Dry/Wet)**
   - Range: 0% – 100%
   - Equal-power crossfade

4. **Output Gain**
   - Range: -12 dB to +6 dB

## Architecture

### DSP Components

- **Circular buffer delay line** (per-channel for stereo)
- **Linear interpolation** for fractional delay
- **Equal-power crossfade** for smooth wet/dry mixing
- **Denormal protection** for CPU efficiency
- **No allocations** in audio callback (real-time safe)

### Technology Stack

- **Framework**: JUCE 7.x
- **Language**: C++17
- **Build System**: CMake
- **Plugin Formats**: VST3, AU (macOS), Standalone

## Building from Source

### Prerequisites

1. **JUCE Framework** (7.0 or later)
   - Download from [https://juce.com/get-juce/](https://juce.com/get-juce/)
   - Or clone: `git clone https://github.com/juce-framework/JUCE.git`

2. **CMake** (3.15 or later)
   ```bash
   # macOS
   brew install cmake
   
   # Windows
   # Download from https://cmake.org/download/
   ```

3. **Compiler**
   - macOS: Xcode Command Line Tools
   - Windows: Visual Studio 2019 or later

### Build Steps

1. **Clone this repository**
   ```bash
   git clone <repository-url>
   cd simple-delay-vst
   ```

2. **Place JUCE in the project**
   ```bash
   # Option 1: Clone JUCE into the project directory
   git clone https://github.com/juce-framework/JUCE.git
   
   # Option 2: Create a symlink to your JUCE installation
   ln -s /path/to/your/JUCE ./JUCE
   ```

3. **Configure with CMake**
   ```bash
   mkdir build
   cd build
   cmake .. -DCMAKE_BUILD_TYPE=Release
   ```

4. **Build**
   ```bash
   # macOS/Linux
   cmake --build . --config Release
   
   # Windows
   cmake --build . --config Release
   ```

5. **Install**
   - Plugins will be automatically copied to your system's plugin folder
   - **macOS**: 
     - VST3: `~/Library/Audio/Plug-Ins/VST3/`
     - AU: `~/Library/Audio/Plug-Ins/Components/`
   - **Windows**: 
     - VST3: `C:\Program Files\Common Files\VST3\`

### Building for Ableton Live

The plugin is configured to work with Ableton Live out of the box. After building:

1. Open Ableton Live
2. Go to **Preferences → Plug-ins**
3. Ensure the plugin paths are scanned
4. Rescan if necessary
5. Find "Simple Delay" in the Audio Effects browser

## Usage

### In Ableton Live

1. Drag "Simple Delay" onto an audio track
2. Adjust parameters in real-time:
   - **Delay Time**: Set echo spacing
   - **Feedback**: Control number of repeats
   - **Mix**: Balance dry/wet signals
   - **Output Gain**: Compensate for volume changes

### Parameter Automation

All parameters support DAW automation:
1. Right-click parameter in Ableton
2. Select "Show Automation"
3. Draw automation curves

### Preset Management

- Use your DAW's preset system
- Parameters are saved with project files
- State is persisted correctly

## Performance

- **Latency**: Zero additional latency
- **CPU Usage**: Minimal (~0.5-1% on modern CPUs)
- **Memory**: ~2MB per instance
- **Thread-Safe**: Real-time audio processing

## Known Limitations

### Not Implemented (By Design)

- ❌ Tempo sync
- ❌ Ping-pong delay
- ❌ Modulation (chorus/flanger effects)
- ❌ Filters
- ❌ Preset browser
- ❌ Oversampling

These features may be added in future versions.

### Platform-Specific Notes

- **macOS**: Both Intel and Apple Silicon supported (Universal Binary)
- **Windows**: 64-bit only

## Code Structure

```
Source/
├── PluginProcessor.h/cpp    # Audio processing & parameter management
├── PluginEditor.h/cpp        # User interface
└── DSP/
    └── DelayLine.h/cpp       # Delay line implementation
```

### Key Classes

- **SimpleDelayAudioProcessor**: Main plugin class
  - Parameter definitions
  - Audio processing loop
  - State save/restore

- **DelayLine**: DSP implementation
  - Circular buffer management
  - Linear interpolation
  - Per-channel processing

- **SimpleDelayAudioProcessorEditor**: UI
  - Parameter controls
  - Visual feedback

## Development

### Testing

Test in multiple hosts:
- Ableton Live (primary target)
- Logic Pro (AU validation)
- Reaper
- Standalone app

### Debugging

```bash
# Build with debug symbols
cmake .. -DCMAKE_BUILD_TYPE=Debug
cmake --build .

# Run standalone version
./build/SimpleDelayVST_artefacts/Debug/Standalone/SimpleDelayVST
```

### Code Style

- C++17 standard
- JUCE coding conventions
- Clear comments for DSP code
- No allocations in audio thread

## Contributing

Contributions are welcome! Please:
1. Fork the repository
2. Create a feature branch
3. Write clean, documented code
4. Test thoroughly
5. Submit a pull request

## License

[Specify your license here]

## Credits

- Built with [JUCE Framework](https://juce.com/)
- Developed for Ableton Live compatibility

## Support

For issues and feature requests, please use the GitHub issue tracker.

---

**Version**: 1.0.0  
**Last Updated**: December 2025
