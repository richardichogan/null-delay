/*
  ==============================================================================
    PluginProcessor.h
    
    Simple Delay VST Plugin - Audio Processor
    
    Features:
    - Delay Time: 1-2000ms with smooth parameter changes
    - Feedback: 0-0.95 (clamped to prevent runaway)
    - Mix: 0-1 (dry/wet crossfade)
    - Output Gain: -12dB to +6dB
    
    All parameters are automatable via AudioProcessorValueTreeState.
  ==============================================================================
*/

#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
#include "DSP/DelayLine.h"

class SimpleDelayAudioProcessor : public juce::AudioProcessor
{
public:
    SimpleDelayAudioProcessor();
    ~SimpleDelayAudioProcessor() override;

    //==============================================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

   #ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
   #endif

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    //==============================================================================
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    //==============================================================================
    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    //==============================================================================
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    //==============================================================================
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    //==============================================================================
    // Parameter access
    juce::AudioProcessorValueTreeState& getParameters() { return parameters; }

private:
    //==============================================================================
    // Parameters
    juce::AudioProcessorValueTreeState parameters;
    
    // Parameter IDs (stable for automation)
    static constexpr const char* PARAM_DELAY_TIME = "delayTime";
    static constexpr const char* PARAM_DELAY_MODE = "delayMode";  // 0 = MS, 1 = Beats
    static constexpr const char* PARAM_DELAY_BEATS = "delayBeats"; // Beat division index
    static constexpr const char* PARAM_FEEDBACK = "feedback";
    static constexpr const char* PARAM_MIX = "mix";
    static constexpr const char* PARAM_OUTPUT_GAIN = "outputGain";
    static constexpr const char* PARAM_PING_PONG = "pingPong";  // 0 = Stereo, 1 = Ping Pong
    
    // Beat divisions for tempo sync
    enum BeatDivision
    {
        WHOLE = 0,      // 1/1
        HALF,           // 1/2
        QUARTER,        // 1/4
        EIGHTH,         // 1/8
        SIXTEENTH,      // 1/16
        DOTTED_HALF,    // 1/2 dotted
        DOTTED_QUARTER, // 1/4 dotted
        DOTTED_EIGHTH,  // 1/8 dotted
        TRIPLET_HALF,   // 1/2 triplet
        TRIPLET_QUARTER,// 1/4 triplet
        TRIPLET_EIGHTH, // 1/8 triplet
        NUM_DIVISIONS
    };
    
    // DSP
    DelayLine delayLine;
    
    // Smoothed parameter values (to avoid zipper noise)
    juce::LinearSmoothedValue<float> smoothedDelayTime;
    juce::LinearSmoothedValue<float> smoothedFeedback;
    juce::LinearSmoothedValue<float> smoothedMix;
    juce::LinearSmoothedValue<float> smoothedGain;
    
    // Tempo sync
    double currentBPM = 120.0;
    
    // Helper functions
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    float calculateDelayTimeMs() const;
    float beatDivisionToBeats(int division) const;
    juce::String getBeatDivisionName(int division) const;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SimpleDelayAudioProcessor)
};
