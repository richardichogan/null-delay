/*
  ==============================================================================
    PluginEditor.cpp
    Null Delay - the window

    One blade of light for each repeat. A blade flares at the moment you hear it.
  ==============================================================================
*/

#include "PluginEditor.h"

namespace
{
    class Repeats : public glass::Picture
    {
    public:
        Repeats (NullDelayAudioProcessor& p, glass::Editor& e) : processor (p), editor (e)
        {
            setMouseCursor (juce::MouseCursor::UpDownLeftRightResizeCursor);
            for (auto* id : { "feedback", "dark", "wear", "mix", "pingPong" })
                values.push_back (p.getParameters().getRawParameterValue (id));
        }
        ~Repeats() override { stop(); }

        // Drag across for time, up and down for feedback
        void mouseDown (const juce::MouseEvent& e) override { last = e.position; }
        void mouseDrag (const juce::MouseEvent& e) override
        {
            const auto moved = e.position - last;
            last = e.position;
            const bool sync = processor.getParameters().getRawParameterValue ("delayMode")->load() > 0.5f;
            if (sync)
            {
                carried += moved.x / (float) getWidth() * 14.0f;
                if (const int steps = (int) carried; steps != 0) { editor.nudge ("delayBeats", (float) steps / 10.0f); carried -= (float) steps; }
            }
            else if (moved.x != 0.0f) editor.nudge ("delayTime", moved.x / (float) getWidth() * 0.8f);
            if (moved.y != 0.0f) editor.nudge ("feedback", -moved.y / (float) getHeight() * 0.8f);
        }

        void draw (glass::Field& f, double now, float dt) override
        {
            const auto ease = [&] (float& v, float target, float rate) { v += (target - v) * (started ? juce::jmin (1.0f, dt * rate) : 1.0f); };
            const float ms = processor.delayMs();
            ease (spread, juce::jlimit (0.0f, 1.0f, std::log (ms / 30.0f) / std::log (2400.0f / 30.0f)), 9.0f);
            ease (feedback, values[0]->load(), 9.0f); ease (dark, values[1]->load(), 9.0f); ease (wear, values[2]->load(), 9.0f);
            ease (mix, values[3]->load(), 9.0f); ease (swap, values[4]->load() > 0.5f ? 1.0f : 0.0f, 8.0f);
            started = true;

            if (const int count = processor.hits.load(); count != heard)
            {
                heard = count;
                times[next] = now;
                next = (next + 1) % times.size();
            }

            const float H = (float) f.h, W = (float) f.w / H;
            const float centre = 0.515f * H, gap = 0.045f + 0.235f * spread, first = -0.5f * W + 0.235f;

            // The floor they stand on
            for (int y = 0; y < f.h; ++y)
            {
                const float glow = std::exp (-std::abs ((float) y - centre) * 540.0f / H * 0.8f);
                if (glow < 0.004f) continue;
                for (int x = 0; x < f.w; ++x) f.add (x, y, 0.045f * glow, 0.055f * glow);
            }

            for (int i = 0; i < 40; ++i)
            {
                const float level = std::pow (feedback, (float) i);
                if (level < 0.012f) break;
                const float sway = i == 0 ? 0.0f : wear * wear * 0.016f * std::sin ((float) now * 1.7f + (float) i * 2.3f) * juce::jmin ((float) i, 5.0f);
                const float x = first + gap * (float) i + sway;
                if (x > 0.5f * W + 0.05f) break;

                float flare = 0.0f;
                for (const double t : times)
                    if (const auto age = (float) (now - t - (double) i * ms * 0.001); age > 0.0f && age < 3.0f)
                        flare += std::exp (-age * 4.5f);

                const float side = i == 0 ? 0.0f : swap * (i % 2 == 1 ? 1.0f : -1.0f);
                const float height = 0.28f * std::pow (level, 0.42f);
                const float up = height * (side < 0.0f ? 1.0f + side : 1.0f) + 0.012f, down = height * (side > 0.0f ? 1.0f - side : 1.0f) + 0.012f;
                const float light = (0.34f + juce::jmin (1.3f, flare) * 2.3f) * std::pow (level, 0.4f) * (i == 0 ? 1.2f : 0.3f + mix);
                const float blue = juce::jlimit (0.06f, 0.94f, 0.06f + dark * (float) i * 0.16f);
                const float thick = 0.0015f + 0.0011f * dark * (float) juce::jmin (i, 8);

                blade.make (thick, 1.5f, 0.0042f, 8.0f, H, H * 0.34f);
                const float px = (x + 0.5f * W) * H;
                const int reach = (int) (H * 0.34f), x0 = juce::jmax (0, (int) px - reach), x1 = juce::jmin (f.w - 1, (int) px + reach);
                across.resize ((size_t) (x1 - x0 + 1));
                for (int c = x0; c <= x1; ++c) across[(size_t) (c - x0)] = blade.at ((float) c + 0.5f - px) * light;

                for (int y = 0; y < f.h; ++y)
                {
                    const float dy = (centre - (float) y) / H, e = dy > 0.0f ? dy / up : -dy / down;
                    if (e > 1.75f) continue;
                    float body = std::exp (-e * e * e * 1.1f);
                    if (wear > 0.01f && i > 0) body *= 1.0f - wear * 0.7f * grain ((float) i * 9.0f, dy * 60.0f + (float) now * 0.6f) * juce::jmin (1.0f, (float) i * 0.3f);
                    if (body < 0.003f) continue;
                    const float white = body * (1.0f - blue) * 1.2f, tint = body * blue * 1.25f;
                    for (int c = x0; c <= x1; ++c) f.add (c, y, across[(size_t) (c - x0)] * white, across[(size_t) (c - x0)] * tint);
                }
            }
        }

    private:
        static float grain (float seed, float y)
        {
            const float whole = std::floor (y), t = y - whole, k = t * t * (3.0f - 2.0f * t);
            const auto at = [seed] (float v) { const float s = std::sin (v * 127.1f + seed * 311.7f) * 43758.55f; return s - std::floor (s); };
            return at (whole) + (at (whole + 1.0f) - at (whole)) * k;
        }

        NullDelayAudioProcessor& processor;
        glass::Editor& editor;
        std::vector<std::atomic<float>*> values;
        std::array<double, 24> times {};
        std::vector<float> across;
        glass::BladeProfile blade;
        juce::Point<float> last;
        size_t next = 0;
        int heard = 0;
        float carried = 0, spread = 0, feedback = 0, dark = 0, wear = 0, mix = 0, swap = 0;
        bool started = false;
    };
}

//==============================================================================
NullDelayAudioProcessorEditor::NullDelayAudioProcessorEditor (NullDelayAudioProcessor& p)
    : glass::Editor (p, p.getParameters(), "Null Delay", 562.0f), processor (p)
{
    setPicture (std::make_unique<Repeats> (p, *this));

    // Time has two sliders, one in milliseconds and one in beats. Sync picks which one shows.
    addDial ("delayTime", "Time");
    addDial ("delayBeats", "Time");
    addDial ("feedback", "Feedback");
    addDial ("dark", "Dark");
    addDial ("wear", "Wear");
    addDial ("mix", "Mix");
    addDial ("outputGain", "Output");
    addWord ("Sync to tempo", "delayMode");
    addWord ("Ping pong", "pingPong");

    synced = value ("delayMode") > 0.5f;
    dials[0]->setVisible (! synced);
    dials[1]->setVisible (synced);

    reading = [this] () -> std::pair<juce::String, juce::String>
    {
        const auto gap = juce::String (juce::roundToInt (processor.delayMs())) + " ms";
        if (value ("delayMode") < 0.5f) return { gap, "between repeats" };
        return { dials[1]->getTextFromValue (dials[1]->getValue()), gap + " at " + juce::String (juce::roundToInt (processor.tempo.load())) + " BPM" };
    };
    open();
}

void NullDelayAudioProcessorEditor::refresh()
{
    if (const bool now = value ("delayMode") > 0.5f; now != synced)
    {
        synced = now;
        dials[0]->setVisible (! synced);
        dials[1]->setVisible (synced);
        resized();
        repaint();
    }
}
