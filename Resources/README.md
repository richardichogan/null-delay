# Resources Folder

This folder contains optional custom graphics for the NULL DELAY plugin.

## 📁 What Goes Here

Place these optional PNG images to customize the plugin's appearance:

1. **knob.png** (512x512px, transparent) - Custom rotary knob texture
2. **background.png** (1024x512px) - Background texture overlay
3. **logo.png** (256x256px, transparent) - Brand logo/badge for title area

## 🎨 How It Works

The plugin automatically detects and loads these images at startup:
- **Images present** → Uses your custom graphics
- **Images missing** → Uses beautiful procedural rendering (default)

No code changes required! Just drop images here and rebuild.

## 🤖 Generating Images

See **AI_IMAGE_PROMPTS.md** for:
- Detailed prompts for DALL-E, Midjourney, Stable Diffusion
- Alternative style suggestions
- Step-by-step generation instructions
- Image editing tips

See **QUICK_START.md** for the fast path.

## 📐 Image Specifications

| File | Dimensions | Format | Notes |
|------|------------|--------|-------|
| knob.png | 512×512px | PNG | Alpha channel required, will be rotated |
| background.png | 1024×512px | PNG | Can be tileable, overlaid at 30% opacity |
| logo.png | 256×256px | PNG | Alpha channel required, displayed at 60px |

## 🎯 Design Guidelines

**Color Palette:**
- Dark gunmetal gray (#1a1a1a to #3a3a3a)
- Deep black (#0a0a0a)
- Red accent (#d94848)
- Light gray for highlights (#e0e0e0)

**Style:**
- Industrial/professional audio equipment aesthetic
- Matte metallic finishes
- Subtle textures and gradients
- Moody, atmospheric lighting
- High contrast for visibility on dark UI

## 🔄 Testing Your Images

1. Place images in this folder
2. Rebuild: `cd build && cmake --build . --config Release`
3. Launch the standalone app or load VST3 in your DAW
4. Images load automatically - no restart needed after first build

## ⚠️ Troubleshooting

**Images not appearing?**
- Check file names exactly match (case-sensitive)
- Verify PNG format and dimensions
- Check console output for loading errors
- Ensure alpha transparency is properly set for knob/logo
- Try rebuilding the plugin

**Images look wrong?**
- Knob should be centered with indicator at top (12 o'clock)
- Background should be dark enough to see white text
- Logo should have sufficient contrast

## 💡 Pro Tips

- **Generate multiple variations** and pick the best
- **Keep style consistent** across all 3 images  
- **Test in dark environments** (how most users will see it)
- **Export at higher resolution** first, then scale down
- **Use vector graphics** if possible, then rasterize

## 🎨 Alternative Workflows

Don't have AI tools? Try these:
- **Photoshop/GIMP:** Create custom graphics manually
- **Figma/Sketch:** Design in vector, export as PNG
- **Photo editing:** Start with stock photos, modify and composite
- **3D software:** Render custom knobs in Blender
- **Community:** Check r/AudioPlugins for shared resources

## 📝 Current Status

```
[ ] knob.png - Using procedural rendering ✨
[ ] background.png - Using procedural rendering ✨  
[ ] logo.png - Using procedural rendering ✨
```

Once you add images, these checkboxes will automatically show "Using custom image 🎨"

---

**Ready to make this plugin truly yours? Start with QUICK_START.md!**
