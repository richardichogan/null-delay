#include "PluginEditor.h"
#include "PluginProcessor.h"

PluginEditor::PluginEditor (PluginProcessor& p)
    : AudioProcessorEditor (&p), processor (p)
{
    // Create sliders for parameters
    delayTimeSlider.setSliderStyle (juce::Slider::LinearHorizontal);
    delayTimeSlider.setRange (1.0, 2000.0);
    delayTimeSlider.setValue (500.0); // Default value
    delayTimeSlider.setTextValueSuffix (" ms");
    delayTimeSliderAttachment.reset (new juce::AudioProcessorValueTreeState::SliderAttachment (processor.parameters, "delayTime", delayTimeSlider));
    addAndMakeVisible (delayTimeSlider);

    feedbackSlider.setSliderStyle (juce::Slider::LinearHorizontal);
    feedbackSlider.setRange (0.0, 0.95);
    feedbackSlider.setValue (0.5); // Default value
    feedbackSliderAttachment.reset (new juce::AudioProcessorValueTreeState::SliderAttachment (processor.parameters, "feedback", feedbackSlider));
    addAndMakeVisible (feedbackSlider);

    mixSlider.setSliderStyle (juce::Slider::LinearHorizontal);
    mixSlider.setRange (0.0, 1.0);
    mixSlider.setValue (0.5); // Default value
    mixSliderAttachment.reset (new juce::AudioProcessorValueTreeState::SliderAttachment (processor.parameters, "mix", mixSlider));
    addAndMakeVisible (mixSlider);

    outputGainSlider.setSliderStyle (juce::Slider::LinearHorizontal);
    outputGainSlider.setRange (-12.0, 6.0);
    outputGainSlider.setValue (0.0); // Default value
    outputGainSliderAttachment.reset (new juce::AudioProcessorValueTreeState::SliderAttachment (processor.parameters, "outputGain", outputGainSlider));
    addAndMakeVisible (outputGainSlider);

    // Set the size of the editor window
    setSize (400, 300);
}

PluginEditor::~PluginEditor()
{
}

void PluginEditor::paint (juce::Graphics& g)
{
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));
}

void PluginEditor::resized()
{
    // Layout the sliders vertically
    auto area = getLocalBounds();
    delayTimeSlider.setBounds (area.removeFromTop (40));
    feedbackSlider.setBounds (area.removeFromTop (40));
    mixSlider.setBounds (area.removeFromTop (40));
    outputGainSlider.setBounds (area.removeFromTop (40));
}