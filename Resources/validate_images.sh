#!/bin/bash
# Image Validator for NULL DELAY Plugin
# Checks if images meet specifications

echo "🔍 NULL DELAY - Custom Image Validator"
echo "======================================="
echo ""

RESOURCES_DIR="/Users/richardhogan/Null-Invocation/simple-delay-vst/Resources"
cd "$RESOURCES_DIR" || exit 1

check_image() {
    local filename=$1
    local expected_width=$2
    local expected_height=$3
    local needs_alpha=$4
    
    echo "Checking $filename..."
    
    if [ ! -f "$filename" ]; then
        echo "  ❌ Not found"
        return 1
    fi
    
    # Check if it's a PNG
    if ! file "$filename" | grep -q "PNG"; then
        echo "  ❌ Not a PNG file"
        return 1
    fi
    
    # Get dimensions using sips (macOS built-in)
    width=$(sips -g pixelWidth "$filename" 2>/dev/null | awk '/pixelWidth:/ {print $2}')
    height=$(sips -g pixelHeight "$filename" 2>/dev/null | awk '/pixelHeight:/ {print $2}')
    
    if [ "$width" != "$expected_width" ] || [ "$height" != "$expected_height" ]; then
        echo "  ⚠️  Dimensions: ${width}×${height} (expected ${expected_width}×${expected_height})"
        echo "      Will be scaled, may affect quality"
    else
        echo "  ✅ Dimensions: ${width}×${height}"
    fi
    
    # Check for alpha channel
    if sips -g hasAlpha "$filename" 2>/dev/null | grep -q "yes"; then
        echo "  ✅ Has alpha channel"
    else
        if [ "$needs_alpha" = "true" ]; then
            echo "  ⚠️  No alpha channel (transparency recommended)"
        else
            echo "  ✅ No alpha channel (OK for this file)"
        fi
    fi
    
    # File size check
    size=$(stat -f%z "$filename")
    size_mb=$(echo "scale=2; $size / 1024 / 1024" | bc)
    if (( $(echo "$size_mb > 5" | bc -l) )); then
        echo "  ⚠️  Large file: ${size_mb}MB (may slow loading)"
    else
        echo "  ✅ File size: ${size_mb}MB"
    fi
    
    echo ""
    return 0
}

# Check each image
ALL_GOOD=true

check_image "knob.png" 512 512 true || ALL_GOOD=false
check_image "background.png" 1024 512 false || ALL_GOOD=false
check_image "logo.png" 256 256 true || ALL_GOOD=false

echo "======================================="
if [ "$ALL_GOOD" = true ]; then
    echo "✅ All images validated!"
    echo ""
    echo "Next step: Rebuild the plugin"
    echo "  cd ../build"
    echo "  cmake --build . --config Release"
else
    echo "⚠️  Some issues detected (see above)"
    echo ""
    echo "Missing images will use beautiful procedural rendering."
    echo "See AI_IMAGE_PROMPTS.md for generation instructions."
fi
