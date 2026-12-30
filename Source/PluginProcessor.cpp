/*
  ==============================================================================
    PluginProcessor.cpp
    Null Delay - audio processor
  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

namespace
{
    // Shortest first, so the slider runs in order
    const struct { const char* name; double beats; } divisions[] =
    {
        { "1/16", 0.25 }, { "1/8 trip", 1.0 / 3.0 }, { "1/8", 0.5 }, { "1/4 trip", 2.0 / 3.0 }, { "1/8 dot", 0.75 }, { "1/4", 1.0 },
        { "1/2 trip", 4.0 / 3.0 }, { "1/4 dot", 1.5 }, { "1/2", 2.0 }, { "1/2 dot", 3.0 }, { "1/1", 4.0 }
    };
}

NullDelayAudioProcessor::NullDelayAudioProcessor()
    : AudioProcessor (BusesProperties().withInput ("Input", juce::AudioChannelSet::stereo(), true)
                                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      parameters (*this, nullptr, "SimpleDelay", createLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout NullDelayAudioProcessor::createLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    using Attributes = juce::AudioParameterFloatAttributes;

    layout.add (std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { "delayTime", 1 }, "Time",
        juce::NormalisableRange<float> (1.0f, 2000.0f, 0.1f, 0.4f), 375.0f, Attributes()
            .withStringFromValueFunction ([] (float v, int) { return (v < 100.0f ? juce::String (v, 1) : juce::String (juce::roundToInt (v))) + " ms"; })));

    layout.add (std::make_unique<juce::AudioParameterBool> (juce::ParameterID { "delayMode", 1 }, "Sync", false));

    juce::StringArray names;
    for (const auto& d : divisions) names.add (d.name);
    layout.add (std::make_unique<juce::AudioParameterChoice> (juce::ParameterID { "delayBeats", 1 }, "Beat", names, 4));

    const auto percent = [&] (const char* id, const char* name, float highest, float start)
    {
        layout.add (std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { id, 1 }, name, juce::NormalisableRange<float> (0.0f, highest), start, Attributes()
            .withStringFromValueFunction ([] (float v, int) { return juce::String (juce::roundToInt (v * 100.0f)) + "%"; })
            .withValueFromStringFunction ([] (const juce::String& t) { return t.getFloatValue() / 100.0f; })));
    };
    percent ("feedback", "Feedback", 0.95f, 0.55f);
    percent ("dark", "Dark", 1.0f, 0.3f);
    percent ("wear", "Wear", 1.0f, 0.15f);
    percent ("mix", "Mix", 1.0f, 0.4f);

    layout.add (std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { "outputGain", 1 }, "Output",
        juce::NormalisableRange<float> (-12.0f, 6.0f, 0.1f), 0.0f, Attributes()
            .withStringFromValueFunction ([] (float v, int) { return juce::String (v, 1) + " dB"; })));

    layout.add (std::make_unique<juce::AudioParameterBool> (juce::ParameterID { "pingPong", 1 }, "Ping pong", false));
    return layout;
}

float NullDelayAudioProcessor::delayMs() const
{
    if (value ("delayMode") < 0.5f) return value ("delayTime");
    const auto beats = divisions[(size_t) juce::jlimit (0, (int) std::size (divisions) - 1, juce::roundToInt (value ("delayBeats")))].beats;
    return juce::jmin (DelayEngine::longestMs, (float) (beats * 60000.0 / tempo.load()));
}

double NullDelayAudioProcessor::getTailLengthSeconds() const
{
    // Until the repeats have faded by 60 dB
    const double each = delayMs() * 0.001, feedback = value ("feedback");
    return feedback < 0.001 ? each : each * (1.0 + std::log (0.001) / std::log (feedback));
}

void NullDelayAudioProcessor::prepareToPlay (double sampleRate, int)
{
    engine.prepare (sampleRate);
    loudness = 0.0f;
    sinceHit = 0;
}

bool NullDelayAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto out = layouts.getMainOutputChannelSet();
    return (out == juce::AudioChannelSet::mono() || out == juce::AudioChannelSet::stereo()) && out == layouts.getMainInputChannelSet();
}

void NullDelayAudioProcessor::processBlock (juce::AudioBuffer<float>& audio, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    if (auto* head = getPlayHead())
        if (const auto where = head->getPosition())
            if (const auto bpm = where->getBpm(); bpm && *bpm > 1.0)
                tempo = *bpm;

    listen (audio);

    DelayEngine::Settings s;
    s.timeMs = delayMs();
    s.feedback = value ("feedback");
    s.dark = value ("dark");
    s.wear = value ("wear");
    s.mix = value ("mix");
    s.gain = juce::Decibels::decibelsToGain (value ("outputGain"));
    s.pingPong = value ("pingPong") > 0.5f;
    engine.process (audio, s);
}

// Notices when a new sound starts, so the window can light each repeat as it happens
void NullDelayAudioProcessor::listen (const juce::AudioBuffer<float>& audio)
{
    const int n = audio.getNumSamples();
    if (n == 0) return;
    const float now = audio.getMagnitude (0, n);
    sinceHit += n;
    if (now > 0.02f && now > loudness * 1.6f && sinceHit > (int) (getSampleRate() * 0.07))
    {
        ++hits;
        sinceHit = 0;
    }
    loudness = juce::jmax (now, loudness * std::exp ((float) -n / (float) (getSampleRate() * 0.12)));
}

juce::AudioProcessorEditor* NullDelayAudioProcessor::createEditor() { return new NullDelayAudioProcessorEditor (*this); }

void NullDelayAudioProcessor::getStateInformation (juce::MemoryBlock& data)
{
    if (const auto xml = parameters.copyState().createXml()) copyXmlToBinary (*xml, data);
}

void NullDelayAudioProcessor::setStateInformation (const void* data, int size)
{
    if (const auto xml = getXmlFromBinary (data, size); xml != nullptr && xml->hasTagName (parameters.state.getType()))
        parameters.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new NullDelayAudioProcessor(); }
