/*
  ==============================================================================
    PluginEditor.h
    
    Simple Delay VST Plugin - User Interface
    
    Clean, minimal UI with vertical slider layout.
    All controls are bound to parameters via AudioProcessorValueTreeState.
  ==============================================================================
*/

#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>
#include "PluginProcessor.h"

class SimpleDelayAudioProcessorEditor  : public juce::AudioProcessorEditor
{
public:
    SimpleDelayAudioProcessorEditor (SimpleDelayAudioProcessor&);
    ~SimpleDelayAudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    SimpleDelayAudioProcessor& audioProcessor;
    
    // UI Components
    juce::Slider delayTimeSlider;
    juce::Slider feedbackSlider;
    juce::Slider mixSlider;
    juce::Slider outputGainSlider;
    juce::Slider beatDivisionSlider;  // Beat division as rotary dial
    
    juce::TextButton delayModeButton;  // Toggle between MS and Beats
    juce::TextButton pingPongButton;   // Toggle between Stereo and Ping Pong
    
    juce::Label delayTimeLabel;
    juce::Label feedbackLabel;
    juce::Label mixLabel;
    juce::Label outputGainLabel;
    juce::Label beatDivisionLabel;
    
    // Parameter attachments
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> delayTimeAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> feedbackAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> mixAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> outputGainAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> beatDivisionAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> delayModeAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> pingPongAttachment;
    
    // Helper to configure a slider and its label
    void configureSlider(juce::Slider& slider, juce::Label& label, const juce::String& labelText);
    void updateDelayControls();
    
    // Custom LookAndFeel for dark moody aesthetic
    class DarkLookAndFeel : public juce::LookAndFeel_V4
    {
    public:
        DarkLookAndFeel();
        
        void drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                            float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                            juce::Slider& slider) override;
        
        void drawLinearSlider(juce::Graphics& g, int x, int y, int width, int height,
                            float sliderPos, float minSliderPos, float maxSliderPos,
                            juce::Slider::SliderStyle style, juce::Slider& slider) override;
        
        void drawButtonBackground(juce::Graphics& g, juce::Button& button,
                                const juce::Colour& backgroundColour,
                                bool shouldDrawButtonAsHighlighted,
                                bool shouldDrawButtonAsDown) override;
        
        void drawLabel(juce::Graphics& g, juce::Label& label) override;
        
        // Custom image resources
        juce::Image knobImage;
        juce::Image backgroundTexture;
        juce::Image logoImage;
        
        void loadCustomImages();
    };
    
    // Visualizer Component
    class DelayVisualizer : public juce::Component, public juce::Timer
    {
    public:
        DelayVisualizer(SimpleDelayAudioProcessor& p) : processor(p)
        {
            startTimerHz(30); // 30 FPS animation
        }
        
        void timerCallback() override
        {
            // Update animation phase
            animationPhase += 0.05f;
            if (animationPhase > 1.0f) animationPhase -= 1.0f;
            repaint();
        }
        
        void paint(juce::Graphics& g) override;
        
    private:
        SimpleDelayAudioProcessor& processor;
        float animationPhase = 0.0f;
    };
    
    DarkLookAndFeel darkLookAndFeel;
    DelayVisualizer visualizer;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SimpleDelayAudioProcessorEditor)
};
