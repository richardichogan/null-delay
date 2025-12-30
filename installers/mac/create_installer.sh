#!/bin/bash

# Simple Delay VST - Mac Installer Script
# Usage: ./create_installer.sh

# Configuration
PLUGIN_NAME="SimpleDelay"
VERSION="1.0.0"
IDENTIFIER="com.nullinvocation.simpledelay"
BUILD_DIR="../../build/SimpleDelayVST_artefacts/Release"
RESOURCES_DIR="../../Resources"
OUTPUT_DIR="Output"

# Create output directory
mkdir -p "$OUTPUT_DIR"

echo "Creating installer for $PLUGIN_NAME v$VERSION..."

# 1. Create VST3 Package
echo "Building VST3 package..."
pkgbuild --root "$BUILD_DIR/VST3" \
         --identifier "$IDENTIFIER.vst3" \
         --version "$VERSION" \
         --install-location "/Library/Audio/Plug-Ins/VST3" \
         "$OUTPUT_DIR/SimpleDelay_VST3.pkg"

# 2. Create AU Package
echo "Building AU package..."
pkgbuild --root "$BUILD_DIR/AU" \
         --identifier "$IDENTIFIER.au" \
         --version "$VERSION" \
         --install-location "/Library/Audio/Plug-Ins/Components" \
         "$OUTPUT_DIR/SimpleDelay_AU.pkg"

# 3. Create Resources Package
echo "Building Resources package..."
# Create a temporary folder structure for resources
mkdir -p "temp_resources/Library/Application Support/Null-Invocation/SimpleDelay/Resources"
cp "$RESOURCES_DIR/"*.png "temp_resources/Library/Application Support/Null-Invocation/SimpleDelay/Resources/"

pkgbuild --root "temp_resources" \
         --identifier "$IDENTIFIER.resources" \
         --version "$VERSION" \
         --install-location "/" \
         "$OUTPUT_DIR/SimpleDelay_Resources.pkg"

# Clean up temp resources
rm -rf "temp_resources"

# 4. Create Distribution XML
echo "Creating distribution XML..."
cat > "$OUTPUT_DIR/distribution.xml" <<EOF
<?xml version="1.0" encoding="utf-8"?>
<installer-gui-script minSpecVersion="1">
    <title>$PLUGIN_NAME</title>
    <welcome file="Welcome.html"/>
    <license file="License.txt"/>
    <background file="background.png" alignment="bottomleft" scaling="none"/>
    <options customize="always" require-scripts="false"/>
    <domains enable_localSystem="true"/>
    <choices-outline>
        <line choice="choice_vst3"/>
        <line choice="choice_au"/>
        <line choice="choice_resources"/>
    </choices-outline>
    <choice id="choice_vst3" title="VST3 Plugin">
        <pkg-ref id="com.nullinvocation.simpledelay.vst3"/>
    </choice>
    <choice id="choice_au" title="Audio Unit Plugin">
        <pkg-ref id="com.nullinvocation.simpledelay.au"/>
    </choice>
    <choice id="choice_resources" title="Resources (Required)" visible="false" selected="true">
        <pkg-ref id="com.nullinvocation.simpledelay.resources"/>
    </choice>
    <pkg-ref id="com.nullinvocation.simpledelay.vst3" version="$VERSION" onConclusion="none">SimpleDelay_VST3.pkg</pkg-ref>
    <pkg-ref id="com.nullinvocation.simpledelay.au" version="$VERSION" onConclusion="none">SimpleDelay_AU.pkg</pkg-ref>
    <pkg-ref id="com.nullinvocation.simpledelay.resources" version="$VERSION" onConclusion="none">SimpleDelay_Resources.pkg</pkg-ref>
</installer-gui-script>
EOF

# Create dummy Welcome and License files if they don't exist
echo "<html><body><h1>Welcome to Simple Delay</h1><p>A dark, moody delay plugin.</p></body></html>" > "$OUTPUT_DIR/Welcome.html"
echo "Simple Delay - Copyright (c) 2025 Null Invocation" > "$OUTPUT_DIR/License.txt"
cp "$RESOURCES_DIR/background.png" "$OUTPUT_DIR/background.png"

# 5. Build Final Product
echo "Building final package..."
productbuild --distribution "$OUTPUT_DIR/distribution.xml" \
             --package-path "$OUTPUT_DIR" \
             --resources "$OUTPUT_DIR" \
             "$OUTPUT_DIR/${PLUGIN_NAME}_Installer_Mac.pkg"

echo "Done! Installer created at $OUTPUT_DIR/${PLUGIN_NAME}_Installer_Mac.pkg"
