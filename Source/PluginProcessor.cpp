/*
  ==============================================================================
    PluginProcessor.cpp
    
    Simple Delay VST Plugin - Audio Processor Implementation
  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
SimpleDelayAudioProcessor::SimpleDelayAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       ),
#endif
       parameters (*this, nullptr, juce::Identifier ("SimpleDelay"), createParameterLayout())
{
    // Initialize smoothed values
    smoothedDelayTime.setCurrentAndTargetValue(500.0f);
    smoothedFeedback.setCurrentAndTargetValue(0.5f);
    smoothedMix.setCurrentAndTargetValue(0.5f);
    smoothedGain.setCurrentAndTargetValue(1.0f);
}

SimpleDelayAudioProcessor::~SimpleDelayAudioProcessor()
{
}

//==============================================================================
juce::AudioProcessorValueTreeState::ParameterLayout SimpleDelayAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;
    
    // Delay Time: 1ms to 2000ms
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID(PARAM_DELAY_TIME, 1),
        "Delay Time",
        juce::NormalisableRange<float>(1.0f, 2000.0f, 0.1f, 0.3f),
        500.0f,
        "ms",
        juce::AudioProcessorParameter::genericParameter,
        [](float value, int) { return juce::String(value, 1) + " ms"; }
    ));
    
    // Delay Mode: 0 = MS, 1 = Beats
    params.push_back(std::make_unique<juce::AudioParameterBool>(
        juce::ParameterID(PARAM_DELAY_MODE, 1),
        "Delay Mode",
        false, // Default to MS mode
        "Mode",
        [](bool value, int) { return value ? "Beats" : "MS"; }
    ));
    
    // Beat Division (only used when in Beats mode)
    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        juce::ParameterID(PARAM_DELAY_BEATS, 1),
        "Beat Division",
        juce::StringArray { "1/1", "1/2", "1/4", "1/8", "1/16", 
                           "1/2 .", "1/4 .", "1/8 .",
                           "1/2 T", "1/4 T", "1/8 T" },
        2 // Default to 1/4
    ));
    
    // Feedback: 0.0 to 0.95
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID(PARAM_FEEDBACK, 1),
        "Feedback",
        juce::NormalisableRange<float>(0.0f, 0.95f, 0.01f),
        0.5f,
        "%",
        juce::AudioProcessorParameter::genericParameter,
        [](float value, int) { return juce::String(value * 100.0f, 0) + " %"; }
    ));
    
    // Mix: 0.0 to 1.0 (dry/wet)
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID(PARAM_MIX, 1),
        "Mix",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f),
        0.5f,
        "%",
        juce::AudioProcessorParameter::genericParameter,
        [](float value, int) { return juce::String(value * 100.0f, 0) + " %"; }
    ));
    
    // Output Gain: -12dB to +6dB
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID(PARAM_OUTPUT_GAIN, 1),
        "Output Gain",
        juce::NormalisableRange<float>(-12.0f, 6.0f, 0.1f),
        0.0f,
        "dB",
        juce::AudioProcessorParameter::genericParameter,
        [](float value, int) { return juce::String(value, 1) + " dB"; }
    ));
    
    // Ping Pong: 0 = Stereo, 1 = Ping Pong
    params.push_back(std::make_unique<juce::AudioParameterBool>(
        juce::ParameterID(PARAM_PING_PONG, 1),
        "Ping Pong",
        false, // Default to stereo mode
        "Ping Pong",
        [](bool value, int) { return value ? "Ping Pong" : "Stereo"; }
    ));
    
    return { params.begin(), params.end() };
}

//==============================================================================
float SimpleDelayAudioProcessor::beatDivisionToBeats(int division) const
{
    switch (division)
    {
        case WHOLE:           return 4.0f;
        case HALF:            return 2.0f;
        case QUARTER:         return 1.0f;
        case EIGHTH:          return 0.5f;
        case SIXTEENTH:       return 0.25f;
        case DOTTED_HALF:     return 3.0f;      // 2 * 1.5
        case DOTTED_QUARTER:  return 1.5f;      // 1 * 1.5
        case DOTTED_EIGHTH:   return 0.75f;     // 0.5 * 1.5
        case TRIPLET_HALF:    return 1.333f;    // 2 / 1.5
        case TRIPLET_QUARTER: return 0.667f;    // 1 / 1.5
        case TRIPLET_EIGHTH:  return 0.333f;    // 0.5 / 1.5
        default:              return 1.0f;
    }
}

float SimpleDelayAudioProcessor::calculateDelayTimeMs() const
{
    bool beatsMode = parameters.getRawParameterValue(PARAM_DELAY_MODE)->load() > 0.5f;
    
    if (beatsMode)
    {
        // Tempo sync mode
        int beatDivision = static_cast<int>(parameters.getRawParameterValue(PARAM_DELAY_BEATS)->load());
        float beats = beatDivisionToBeats(beatDivision);
        
        // Convert beats to milliseconds: (beats / BPM) * 60000
        float delayMs = (beats / currentBPM) * 60000.0f;
        
        // Clamp to valid range
        return juce::jlimit(1.0f, 2000.0f, delayMs);
    }
    else
    {
        // MS mode - use direct time parameter
        return parameters.getRawParameterValue(PARAM_DELAY_TIME)->load();
    }
}

//==============================================================================
const juce::String SimpleDelayAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool SimpleDelayAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool SimpleDelayAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool SimpleDelayAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double SimpleDelayAudioProcessor::getTailLengthSeconds() const
{
    // Return the maximum delay time as tail length
    return 2.0; // 2 seconds max
}

int SimpleDelayAudioProcessor::getNumPrograms()
{
    return 1;
}

int SimpleDelayAudioProcessor::getCurrentProgram()
{
    return 0;
}

void SimpleDelayAudioProcessor::setCurrentProgram (int index)
{
    juce::ignoreUnused (index);
}

const juce::String SimpleDelayAudioProcessor::getProgramName (int index)
{
    juce::ignoreUnused (index);
    return {};
}

void SimpleDelayAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
    juce::ignoreUnused (index, newName);
}

//==============================================================================
void SimpleDelayAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    // Prepare delay line with max 2000ms delay
    delayLine.prepare(sampleRate, 2000.0f, getTotalNumInputChannels());
    
    // Reset smoothed values with appropriate ramp length (20ms)
    const double rampLengthSeconds = 0.02;
    smoothedDelayTime.reset(sampleRate, rampLengthSeconds);
    smoothedFeedback.reset(sampleRate, rampLengthSeconds);
    smoothedMix.reset(sampleRate, rampLengthSeconds);
    smoothedGain.reset(sampleRate, rampLengthSeconds);
    
    // Set initial target values from parameters
    smoothedDelayTime.setCurrentAndTargetValue(
        parameters.getRawParameterValue(PARAM_DELAY_TIME)->load());
    smoothedFeedback.setCurrentAndTargetValue(
        parameters.getRawParameterValue(PARAM_FEEDBACK)->load());
    smoothedMix.setCurrentAndTargetValue(
        parameters.getRawParameterValue(PARAM_MIX)->load());
    
    float gainDb = parameters.getRawParameterValue(PARAM_OUTPUT_GAIN)->load();
    smoothedGain.setCurrentAndTargetValue(juce::Decibels::decibelsToGain(gainDb));
}

void SimpleDelayAudioProcessor::releaseResources()
{
    delayLine.reset();
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool SimpleDelayAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
  #else
    // Support mono and stereo
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    // Input and output layout must match
   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
  #endif
}
#endif

void SimpleDelayAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ignoreUnused (midiMessages);
    juce::ScopedNoDenormals noDenormals;

    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    // Clear any extra output channels
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

    // Get tempo from DAW
    if (auto* playHead = getPlayHead())
    {
        if (auto positionInfo = playHead->getPosition())
        {
            if (positionInfo->getBpm().hasValue())
            {
                currentBPM = *positionInfo->getBpm();
            }
        }
    }
    
    // Calculate delay time (handles both MS and Beats modes)
    float delayTimeMs = calculateDelayTimeMs();
    float feedback = parameters.getRawParameterValue(PARAM_FEEDBACK)->load();
    float mix = parameters.getRawParameterValue(PARAM_MIX)->load();
    float gainDb = parameters.getRawParameterValue(PARAM_OUTPUT_GAIN)->load();
    
    // Set target values for smoothing
    smoothedDelayTime.setTargetValue(delayTimeMs);
    smoothedFeedback.setTargetValue(feedback);
    smoothedMix.setTargetValue(mix);
    smoothedGain.setTargetValue(juce::Decibels::decibelsToGain(gainDb));
    
    // Process each channel
    for (int channel = 0; channel < totalNumInputChannels; ++channel)
    {
        auto* channelData = buffer.getWritePointer (channel);
        
        for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
        {
            // Get smoothed parameter values (per-sample for smooth changes)
            float currentDelayMs = smoothedDelayTime.getNextValue();
            float currentFeedback = smoothedFeedback.getNextValue();
            float currentMix = smoothedMix.getNextValue();
            float currentGain = smoothedGain.getNextValue();
            
            // Convert delay time to samples
            float delaySamples = (currentDelayMs * 0.001f) * static_cast<float>(getSampleRate());
            delayLine.setDelaySamples(delaySamples);
            
            // Read input sample
            float inputSample = channelData[sample];
            
            // Read delayed sample
            float delayedSample = delayLine.readSample(channel);
            
            // Clamp feedback to safe range
            currentFeedback = juce::jlimit(0.0f, 0.95f, currentFeedback);
            
            // Calculate feedback signal
            float feedbackSample = inputSample + (delayedSample * currentFeedback);
            
            // Write to delay buffer
            delayLine.writeSample(channel, feedbackSample);
            
            // Mix dry and wet signals (equal-power crossfade)
            float dryGain = std::cos(currentMix * juce::MathConstants<float>::halfPi);
            float wetGain = std::sin(currentMix * juce::MathConstants<float>::halfPi);
            
            float outputSample = (inputSample * dryGain) + (delayedSample * wetGain);
            
            // Apply output gain
            outputSample *= currentGain;
            
            // Write output
            channelData[sample] = outputSample;
        }
    }
}

//==============================================================================
bool SimpleDelayAudioProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessorEditor* SimpleDelayAudioProcessor::createEditor()
{
    return new SimpleDelayAudioProcessorEditor (*this);
}

//==============================================================================
void SimpleDelayAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    // Save parameter state
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void SimpleDelayAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    // Restore parameter state
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
    
    if (xmlState.get() != nullptr)
        if (xmlState->hasTagName (parameters.state.getType()))
            parameters.replaceState (juce::ValueTree::fromXml (*xmlState));
}

//==============================================================================
// This creates new instances of the plugin
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new SimpleDelayAudioProcessor();
}