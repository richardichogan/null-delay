/*
  ==============================================================================
    PluginEditor.h
    Null Delay - the window
  ==============================================================================
*/

#pragma once
#include "PluginProcessor.h"
#include "look/BlackGlass.h"

class NullDelayAudioProcessorEditor : public glass::Editor
{
public:
    explicit NullDelayAudioProcessorEditor (NullDelayAudioProcessor&);

private:
    void refresh() override;

    NullDelayAudioProcessor& processor;
    bool synced = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (NullDelayAudioProcessorEditor)
};
