#ifndef PLUGINPROCESSOR_H
#define PLUGINPROCESSOR_H

#include <JuceHeader.h>

class SimpleDelayAudioProcessor : public juce::AudioProcessor
{
public:
    SimpleDelayAudioProcessor();
    ~SimpleDelayAudioProcessor() override;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    #ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    #endif
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorValueTreeState parameters;

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

private:
    // DSP variables
    float delayTimeInSamples;
    float feedback;
    float mix;
    float outputGain;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SimpleDelayAudioProcessor)
};

#endif // PLUGINPROCESSOR_H