/*
  ==============================================================================
    DelayEngine.cpp
  ==============================================================================
*/

#include "DelayEngine.h"
#include <cmath>

void DelayEngine::prepare (double sampleRate)
{
    rate = sampleRate > 0.0 ? sampleRate : 44100.0;
    const int size = juce::nextPowerOfTwo ((int) std::ceil ((longestMs + 60.0) * 0.001 * rate) + 8);
    for (auto& l : line) l.assign ((size_t) size, 0.0f);
    mask = size - 1;
    reset();
}

void DelayEngine::reset()
{
    for (auto& l : line) std::fill (l.begin(), l.end(), 0.0f);
    low1 = low2 = rumble = {};
    position = 0;
    fade = 1.0f;
    fresh = true;
}

float DelayEngine::read (int channel, float delaySamples) const
{
    const auto& l = line[(size_t) channel];
    const int whole = (int) delaySamples;
    const float f = delaySamples - (float) whole;
    const auto at = [&] (int back) { return l[(size_t) ((position - back) & mask)]; };
    const float a = at (whole - 1), b = at (whole), c = at (whole + 1), d = at (whole + 2);
    const float c1 = 0.5f * (c - a), c2 = a - 2.5f * b + 2.0f * c - 0.5f * d, c3 = 0.5f * (d - a) + 1.5f * (b - c);
    return ((c3 * f + c2) * f + c1) * f + b;
}

void DelayEngine::process (juce::AudioBuffer<float>& audio, const Settings& s)
{
    const int channels = juce::jmin (2, audio.getNumChannels()), samples = audio.getNumSamples();
    if (channels == 0 || mask == 0) return;

    const float target = juce::jlimit (3.0f, (float) (longestMs * 0.001 * rate), (float) (s.timeMs * 0.001 * rate));
    const float wantFeedback = juce::jlimit (0.0f, 0.95f, s.feedback);
    const float wantCross = s.pingPong && channels == 2 ? 1.0f : 0.0f;

    if (fresh)
    {
        delay = target; feedback = wantFeedback; dark = s.dark; wear = s.wear; mix = s.mix; gain = s.gain; cross = wantCross;
        fresh = false;
    }

    const auto speed = [this] (double seconds) { return 1.0f - (float) std::exp (-1.0 / (seconds * rate)); };
    const float quick = speed (0.015), glide = speed (0.09);
    const float fadeStep = (float) (1.0 / (0.035 * rate));
    const double wowStep = juce::MathConstants<double>::twoPi * 0.63 / rate, flutterStep = juce::MathConstants<double>::twoPi * 6.7 / rate;
    const float wanderSpeed = speed (0.35);
    const float ms = (float) (rate * 0.001);

    // Dark: two gentle low-pass stages and a little less rumble, applied on every pass
    const float cutoff = 19000.0f * std::pow (0.05f, juce::jlimit (0.0f, 1.0f, s.dark));
    const float lowpass = 1.0f - std::exp (-juce::MathConstants<float>::twoPi * juce::jmin (cutoff, (float) rate * 0.45f) / (float) rate);
    const float highpass = 1.0f - std::exp (-juce::MathConstants<float>::twoPi * (12.0f + 110.0f * s.dark) / (float) rate);

    float* out[2] = { audio.getWritePointer (0), channels == 2 ? audio.getWritePointer (1) : nullptr };

    for (int i = 0; i < samples; ++i)
    {
        feedback += (wantFeedback - feedback) * quick;
        dark += (s.dark - dark) * quick;
        wear += (s.wear - wear) * quick;
        mix += (s.mix - mix) * quick;
        gain += (s.gain - gain) * quick;
        cross += (wantCross - cross) * quick;

        if (fade >= 1.0f && std::abs (target - delay) > delay * 0.2f + 8.0f * ms)
        {
            previousDelay = delay;
            delay = target;
            fade = 0.0f;
        }
        delay += (target - delay) * glide;
        fade = juce::jmin (1.0f, fade + fadeStep);

        // Wear: slow wow, quick flutter and a little aimless wandering
        if (--wanderCount <= 0) { wanderTarget = random.nextFloat() * 2.0f - 1.0f; wanderCount = (int) (rate * (0.15 + 0.4 * random.nextFloat())); }
        wander += (wanderTarget - wander) * wanderSpeed;
        wow += wowStep;
        flutter += flutterStep;
        if (wow > 1.0e4) { wow = std::fmod (wow, juce::MathConstants<double>::twoPi); flutter = std::fmod (flutter, juce::MathConstants<double>::twoPi); }
        const float room = juce::jmin (1.0f, delay / (40.0f * ms));
        const float depth = wear * wear * room * ms;

        float wet[2] {}, dry[2] {};
        for (int c = 0; c < channels; ++c)
        {
            float shift = 0.0f;
            if (depth > 1.0e-5f)
                shift = depth * (2.6f * ((float) std::sin (wow + c * 0.5) + wander + 2.0f) + 0.16f * ((float) std::sin (flutter + c * 0.9) + 1.0f));
            wet[c] = read (c, juce::jmax (2.0f, delay + shift));
            if (fade < 1.0f)
            {
                const float k = fade * juce::MathConstants<float>::halfPi;
                wet[c] = wet[c] * std::sin (k) + read (c, juce::jmax (2.0f, previousDelay + shift)) * std::cos (k);
            }

            // Tone
            low1[(size_t) c] += (wet[c] - low1[(size_t) c]) * lowpass;
            low2[(size_t) c] += (low1[(size_t) c] - low2[(size_t) c]) * lowpass;
            const float toned = wet[c] + (low2[(size_t) c] - wet[c]) * juce::jmin (1.0f, dark * 12.0f);
            rumble[(size_t) c] += (toned - rumble[(size_t) c]) * highpass;
            wet[c] = toned - rumble[(size_t) c];

            // Old tape squashes loud sounds
            const float drive = 1.0f + 1.8f * wear;
            wet[c] += (std::tanh (wet[c] * drive) / drive - wet[c]) * wear;
            if (std::abs (wet[c]) < 1.0e-15f) wet[c] = 0.0f;
            dry[c] = out[c][i];
        }

        if (channels == 2)
        {
            // Ping pong: everything goes in on the left, then each repeat swaps sides
            const float both = 0.5f * (dry[0] + dry[1]);
            const float inL = dry[0] + (both - dry[0]) * cross, inR = dry[1] * (1.0f - cross);
            line[0][(size_t) position] = inL + feedback * (wet[0] + (wet[1] - wet[0]) * cross);
            line[1][(size_t) position] = inR + feedback * (wet[1] + (wet[0] - wet[1]) * cross);
        }
        else
            line[0][(size_t) position] = dry[0] + feedback * wet[0];

        position = (position + 1) & mask;

        const float angle = mix * juce::MathConstants<float>::halfPi, dryGain = std::cos (angle) * gain, wetGain = std::sin (angle) * gain;
        for (int c = 0; c < channels; ++c)
            out[c][i] = dry[c] * dryGain + wet[c] * wetGain;
    }
}
