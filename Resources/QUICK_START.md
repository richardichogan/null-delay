# Quick Start: Add Custom Graphics

## 1️⃣ Generate 3 Images

Use AI tool (DALL-E, Midjourney, Stable Diffusion) with these quick prompts:

### Knob (512x512px PNG, transparent):
"Dark metallic control knob, top view, brushed metal, red indicator line, transparent background"

### Background (1024x512px PNG):
"Dark industrial metal texture, horizontal grain, gunmetal gray to black, moody atmosphere"

### Logo (256x256px PNG, transparent):
"Minimal 'NULL DELAY' badge, metallic, red accents, sci-fi audio plugin logo, transparent background"

## 2️⃣ Save Files Here
```
/Users/richardhogan/Null-Invocation/simple-delay-vst/Resources/
├── knob.png
├── background.png
└── logo.png
```

## 3️⃣ Rebuild
```bash
cd /Users/richardhogan/Null-Invocation/simple-delay-vst/build
/opt/homebrew/bin/cmake --build . --config Release
```

## 4️⃣ Enjoy! 🎉

The plugin automatically loads custom images. No code changes needed!

---

**See AI_IMAGE_PROMPTS.md for detailed prompts and alternatives.**
