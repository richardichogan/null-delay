#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "DSP/DelayLine.h"

SimpleDelayVSTAudioProcessor::SimpleDelayVSTAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties().withOutput ("Output", juce::AudioChannelSet::stereo(), true))
#endif
{
    // Initialize parameters
    parameters.createAndAddParameter("delayTime", "Delay Time", "Delay Time", 
        juce::NormalisableRange<float>(0.001f, 2.0f), 0.5f, nullptr, nullptr);
    parameters.createAndAddParameter("feedback", "Feedback", "Feedback", 
        juce::NormalisableRange<float>(0.0f, 0.95f), 0.5f, nullptr, nullptr);
    parameters.createAndAddParameter("mix", "Mix", "Mix", 
        juce::NormalisableRange<float>(0.0f, 1.0f), 0.5f, nullptr, nullptr);
    parameters.createAndAddParameter("outputGain", "Output Gain", "Output Gain", 
        juce::NormalisableRange<float>(-12.0f, 6.0f), 0.0f, nullptr, nullptr);

    parameters.state = juce::ValueTree("Parameters");
    parameters.addParameterListener("delayTime", this);
    parameters.addParameterListener("feedback", this);
    parameters.addParameterListener("mix", this);
    parameters.addParameterListener("outputGain", this);
}

SimpleDelayVSTAudioProcessor::~SimpleDelayVSTAudioProcessor()
{
}

void SimpleDelayVSTAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    // Prepare delay line
    delayLine.setSampleRate(sampleRate);
    delayLine.setMaxDelayTime(2.0f); // 2000 ms
}

void SimpleDelayVSTAudioProcessor::releaseResources()
{
    // Release resources if needed
}

void SimpleDelayVSTAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

    float delayTime = *parameters.getRawParameterValue("delayTime") * getSampleRate();
    float feedback = *parameters.getRawParameterValue("feedback");
    float mix = *parameters.getRawParameterValue("mix");
    float outputGain = *parameters.getRawParameterValue("outputGain");

    for (int channel = 0; channel < totalNumInputChannels; ++channel)
    {
        auto* channelData = buffer.getWritePointer (channel);
        for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
        {
            float delayedSample = delayLine.readSample(channel);
            float inputSample = channelData[sample];

            // Apply feedback
            float outputSample = (inputSample + delayedSample * feedback) * (1.0f - mix);
            channelData[sample] = outputSample + (delayedSample * mix);
            
            // Write to delay line
            delayLine.writeSample(channel, inputSample + delayedSample * feedback);
        }
    }
}

void SimpleDelayVSTAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    // Save parameters
    auto state = parameters.state;
    copyXmlToBinary(state.createXml(), destData);
}

void SimpleDelayVSTAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    // Restore parameters
    if (auto xmlState = getXmlFromBinary(data, sizeInBytes))
    {
        parameters.state = juce::ValueTree::fromXml(*xmlState);
    }
}