/*
  ==============================================================================
    PluginProcessor.h
    Null Delay - audio processor
  ==============================================================================
*/

#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "DSP/DelayEngine.h"

class NullDelayAudioProcessor : public juce::AudioProcessor
{
public:
    NullDelayAudioProcessor();

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override { engine.reset(); }
    bool isBusesLayoutSupported (const BusesLayout&) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override;

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;

    juce::AudioProcessorValueTreeState& getParameters() { return parameters; }

    // The gap between repeats, whichever way it is being set
    float delayMs() const;

    // For the window: the tempo in use, and a count that goes up each time a new sound arrives
    std::atomic<double> tempo { 120.0 };
    std::atomic<int> hits { 0 };

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();
    float value (const char* id) const { return parameters.getRawParameterValue (id)->load(); }
    void listen (const juce::AudioBuffer<float>&);

    juce::AudioProcessorValueTreeState parameters;
    DelayEngine engine;
    float loudness = 0.0f;
    int sinceHit = 0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (NullDelayAudioProcessor)
};
