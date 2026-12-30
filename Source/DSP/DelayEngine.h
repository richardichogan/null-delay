/*
  ==============================================================================
    DelayEngine.h

    Input -> delay line -> tone and wear -> back round again.
    Both channels move together, sample by sample, so left and right never drift
    apart. Nothing is allocated once prepare() has run.
  ==============================================================================
*/

#pragma once
#include <juce_audio_basics/juce_audio_basics.h>
#include <array>
#include <vector>

class DelayEngine
{
public:
    static constexpr float longestMs = 8000.0f;

    struct Settings
    {
        float timeMs = 375.0f;
        float feedback = 0.5f;   // 0 to 0.95
        float dark = 0.0f;       // 0 leaves the repeats alone, 1 loses more top on every pass
        float wear = 0.0f;       // 0 is clean, 1 is a tape machine that needs a service
        float mix = 0.5f;
        float gain = 1.0f;
        bool pingPong = false;
    };

    void prepare (double sampleRate);
    void reset();
    void process (juce::AudioBuffer<float>& audio, const Settings& settings);

private:
    float read (int channel, float delaySamples) const;

    std::array<std::vector<float>, 2> line;
    int mask = 0, position = 0;
    double rate = 44100.0;
    bool fresh = true;

    // Small moves of Time glide, like a tape machine. Big jumps cross-fade.
    float delay = 0.0f, previousDelay = 0.0f, fade = 1.0f;

    float feedback = 0, dark = 0, wear = 0, mix = 0, gain = 1, cross = 0;
    double wow = 0.0, flutter = 0.0;
    float wander = 0.0f, wanderTarget = 0.0f;
    int wanderCount = 0;
    std::array<float, 2> low1 {}, low2 {}, rumble {};
    juce::Random random { 11 };
};
