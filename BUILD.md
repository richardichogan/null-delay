# Quick Start Build Guide

## Prerequisites Checklist

- [ ] JUCE Framework installed or cloned
- [ ] CMake 3.15+ installed
- [ ] C++17 compiler (Xcode/Visual Studio)

## 5-Minute Build

### 1. Get JUCE

```bash
# Clone JUCE into project directory
git clone https://github.com/juce-framework/JUCE.git
```

### 2. Configure

```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
```

### 3. Build

```bash
cmake --build . --config Release
```

### 4. Test

The plugin will be automatically installed to:
- **macOS VST3**: `~/Library/Audio/Plug-Ins/VST3/SimpleDelayVST.vst3`
- **macOS AU**: `~/Library/Audio/Plug-Ins/Components/SimpleDelayVST.component`
- **Windows VST3**: `C:\Program Files\Common Files\VST3\SimpleDelayVST.vst3`

Open Ableton Live and rescan plugins!

## Troubleshooting

### JUCE Not Found
```bash
# Make sure JUCE folder exists in project root
ls -la JUCE/

# Or set JUCE path manually in CMakeLists.txt
```

### Build Errors
```bash
# Clean and rebuild
rm -rf build
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . --config Release
```

### Plugin Not Showing in Ableton
1. Go to Preferences → Plug-ins
2. Check "Use VST3 Plug-in System Folders"
3. Click "Rescan"
4. Look for "Simple Delay" in Audio Effects

## Development Build

For debugging:
```bash
cmake .. -DCMAKE_BUILD_TYPE=Debug
cmake --build . --config Debug

# Run standalone version
./SimpleDelayVST_artefacts/Debug/Standalone/SimpleDelayVST
```

## Platform-Specific Notes

### macOS
- Install Xcode Command Line Tools: `xcode-select --install`
- Builds Universal Binary (Intel + Apple Silicon)

### Windows
- Use Visual Studio 2019 or later
- Open CMake GUI or use command line
- Select "x64" architecture

## Next Steps

See `README_DETAILED.md` for complete documentation.
