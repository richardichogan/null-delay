/*
  ==============================================================================
    PluginEditor.cpp
    
    Simple Delay VST Plugin - User Interface Implementation
    Dark, moody aesthetic
  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
// Dark LookAndFeel Implementation
//==============================================================================
SimpleDelayAudioProcessorEditor::DarkLookAndFeel::DarkLookAndFeel()
{
    // Replika-inspired dark metallic color scheme
    setColour(juce::ResizableWindow::backgroundColourId, juce::Colour(0xff2a2a2a));
    setColour(juce::Slider::thumbColourId, juce::Colour(0xffd94848));  // Red accent like Replika
    setColour(juce::Slider::trackColourId, juce::Colour(0xff1a1a1a));
    setColour(juce::Slider::backgroundColourId, juce::Colour(0xff0f0f0f));
    setColour(juce::Slider::textBoxTextColourId, juce::Colour(0xffe0e0e0));
    setColour(juce::Slider::textBoxBackgroundColourId, juce::Colour(0xff1a1a1a));
    setColour(juce::Slider::textBoxOutlineColourId, juce::Colour(0xff3a3a3a));
    setColour(juce::Label::textColourId, juce::Colour(0xffc0c0c0));
    setColour(juce::TextButton::buttonColourId, juce::Colour(0xff1a1a1a));
    setColour(juce::TextButton::textColourOffId, juce::Colour(0xff808080));
    setColour(juce::TextButton::textColourOnId, juce::Colour(0xffd94848));
    setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xff1a1a1a));
    setColour(juce::ComboBox::textColourId, juce::Colour(0xffe0e0e0));
    setColour(juce::ComboBox::outlineColourId, juce::Colour(0xff3a3a3a));
    
    // Load custom images
    loadCustomImages();
}

void SimpleDelayAudioProcessorEditor::DarkLookAndFeel::loadCustomImages()
{
    // Find Resources directory - try multiple locations
    juce::File resourcesDir;
    
    // Try 1: Next to executable (for standalone app in Contents/MacOS/)
    auto exeFile = juce::File::getSpecialLocation(juce::File::currentExecutableFile);
    auto appDir = exeFile.getParentDirectory().getParentDirectory().getParentDirectory();
    auto tryDir = appDir.getParentDirectory().getChildFile("Resources");
    
    if (tryDir.exists())
    {
        resourcesDir = tryDir;
    }
    else
    {
        // Try 2: Standard System Locations (Installers)
        #if JUCE_MAC
            tryDir = juce::File("/Library/Application Support/Null-Invocation/SimpleDelay/Resources");
        #else
            tryDir = juce::File::getSpecialLocation(juce::File::commonApplicationDataDirectory)
                .getChildFile("Null-Invocation/SimpleDelay/Resources");
        #endif
        
        if (tryDir.exists())
        {
            resourcesDir = tryDir;
        }
        else
        {
            // Try 3: In user's Documents (Development)
            tryDir = juce::File::getSpecialLocation(juce::File::userDocumentsDirectory)
                .getChildFile("Null-Invocation/simple-delay-vst/Resources");
            if (tryDir.exists())
                resourcesDir = tryDir;
            else
            {
                // Try 4: Absolute path to project (Development fallback)
                resourcesDir = juce::File("/Users/richardhogan/Null-Invocation/simple-delay-vst/Resources");
            }
        }
    }
    
    // Load knob image
    auto knobFile = resourcesDir.getChildFile("knob.png");
    if (knobFile.existsAsFile())
    {
        knobImage = juce::ImageCache::getFromFile(knobFile);
        DBG("Loaded knob image from: " + knobFile.getFullPathName());
    }
    
    // Try to load background texture
    auto bgFile = resourcesDir.getChildFile("background.png");
    if (bgFile.existsAsFile())
    {
        backgroundTexture = juce::ImageCache::getFromFile(bgFile);
        DBG("Loaded background image from: " + bgFile.getFullPathName());
    }
    
    // Try to load logo
    auto logoFile = resourcesDir.getChildFile("logo.png");
    if (logoFile.existsAsFile())
    {
        logoImage = juce::ImageCache::getFromFile(logoFile);
        DBG("Loaded logo image from: " + logoFile.getFullPathName());
    }
}

void SimpleDelayAudioProcessorEditor::DarkLookAndFeel::drawRotarySlider(
    juce::Graphics& g, int x, int y, int width, int height,
    float sliderPos, float rotaryStartAngle, float rotaryEndAngle, juce::Slider& slider)
{
    auto bounds = juce::Rectangle<int>(x, y, width, height).toFloat().reduced(10);
    auto radius = juce::jmin(bounds.getWidth(), bounds.getHeight()) / 2.0f;
    auto centerX = bounds.getCentreX();
    auto centerY = bounds.getCentreY();
    auto toAngle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);
    
    // Use image if available
    if (knobImage.isValid())
    {
        g.setImageResamplingQuality(juce::Graphics::highResamplingQuality);
        
        auto imgW = knobImage.getWidth();
        auto imgH = knobImage.getHeight();
        
        // Calculate scale to fit the knob in the bounds
        // Use slightly smaller than full bounds to allow for rotation without clipping if square
        float scale = (radius * 2.0f) / (float)juce::jmax(imgW, imgH);
        
        auto transform = juce::AffineTransform::translation(-(float)imgW * 0.5f, -(float)imgH * 0.5f)
                            .rotated(toAngle)
                            .scaled(scale)
                            .translated(centerX, centerY);
                            
        g.drawImageTransformed(knobImage, transform);
        
        // Add lighting/glow to indicate value
        // Draw a glowing arc around the knob
        auto arcRadius = radius * 0.85f; // Just inside the edge
        juce::Path valueArc;
        valueArc.addCentredArc(centerX, centerY, arcRadius, arcRadius,
                               0.0f, rotaryStartAngle, toAngle, true);
        
        // Outer glow
        g.setColour(juce::Colour(0xff4aa3df).withAlpha(0.4f)); // Cyan/Blue glow
        g.strokePath(valueArc, juce::PathStrokeType(8.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        
        // Inner bright core
        g.setColour(juce::Colour(0xff80c7ff)); // Brighter cyan
        g.strokePath(valueArc, juce::PathStrokeType(2.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        
        // Add a small light marker at the current position
        auto pointerRadius = radius * 0.75f;
        auto pointerX = centerX + std::cos(toAngle - juce::MathConstants<float>::halfPi) * pointerRadius;
        auto pointerY = centerY + std::sin(toAngle - juce::MathConstants<float>::halfPi) * pointerRadius;
        
        // Marker glow
        g.setColour(juce::Colour(0xff4aa3df).withAlpha(0.6f));
        g.fillEllipse(pointerX - 4, pointerY - 4, 8, 8);
        
        // Marker core
        g.setColour(juce::Colour(0xffffffff));
        g.fillEllipse(pointerX - 2, pointerY - 2, 4, 4);
        
        return;
    }

    // Fallback to procedural rendering if image not found
    // Drop shadow for depth
    g.setColour(juce::Colour(0xff000000).withAlpha(0.5f));
    g.fillEllipse(bounds.translated(0, 2).reduced(8));
    
    // Outer metallic ring with bevel
    g.setGradientFill(juce::ColourGradient(
        juce::Colour(0xff2a2a2a), centerX, centerY - radius,
        juce::Colour(0xff0a0a0a), centerX, centerY + radius,
        false));
    g.fillEllipse(bounds);
    
    // Inner shadow for depth
    g.setGradientFill(juce::ColourGradient(
        juce::Colour(0xff000000), centerX, centerY - radius,
        juce::Colour(0xff1a1a1a), centerX, centerY + radius,
        false));
    g.fillEllipse(bounds.reduced(3));
    
    // Main knob body with enhanced metallic gradient
    auto knobBounds = bounds.reduced(8);
    g.setGradientFill(juce::ColourGradient(
        juce::Colour(0xff454545), centerX, knobBounds.getY(),
        juce::Colour(0xff151515), centerX, knobBounds.getBottom(),
        false));
    g.fillEllipse(knobBounds);
    
    // Highlight for glossy effect
    auto highlightBounds = knobBounds.reduced(knobBounds.getWidth() * 0.15f);
    highlightBounds.setHeight(highlightBounds.getHeight() * 0.4f);
    g.setGradientFill(juce::ColourGradient(
        juce::Colour(0xff5a5a5a).withAlpha(0.6f), centerX, highlightBounds.getY(),
        juce::Colour(0xff2a2a2a).withAlpha(0.0f), centerX, highlightBounds.getBottom(),
        false));
    g.fillEllipse(highlightBounds);
    
    // Red value arc with glow
    auto arcRadius = radius * 0.75f;
    juce::Path valueArc;
    valueArc.addCentredArc(centerX, centerY, arcRadius, arcRadius,
                           0.0f, rotaryStartAngle, toAngle, true);
    
    // Glow effect
    g.setColour(juce::Colour(0xffd94848).withAlpha(0.3f));
    g.strokePath(valueArc, juce::PathStrokeType(6.0f, juce::PathStrokeType::curved));
    
    // Main arc
    g.setColour(juce::Colour(0xffd94848));
    g.strokePath(valueArc, juce::PathStrokeType(3.0f, juce::PathStrokeType::curved));
    
    // Subtle background arc
    juce::Path backgroundArc;
    backgroundArc.addCentredArc(centerX, centerY, arcRadius, arcRadius,
                                0.0f, rotaryStartAngle, rotaryEndAngle, true);
    g.setColour(juce::Colour(0xff0a0a0a));
    g.strokePath(backgroundArc, juce::PathStrokeType(3.0f, juce::PathStrokeType::curved));
    
    // Pointer indicator with shadow
    juce::Path pointer;
    auto pointerLength = radius * 0.5f;
    auto pointerThickness = 2.5f;
    pointer.addRectangle(-pointerThickness * 0.5f, -pointerLength, pointerThickness, pointerLength * 0.7f);
    
    auto pointerTransform = juce::AffineTransform::rotation(toAngle).translated(centerX, centerY);
    
    // Pointer shadow
    g.setColour(juce::Colour(0xff000000).withAlpha(0.5f));
    g.fillPath(pointer, pointerTransform.translated(1, 1));
    
    // Pointer
    g.setColour(juce::Colour(0xfff0f0f0));
    g.fillPath(pointer, pointerTransform);
}

void SimpleDelayAudioProcessorEditor::DarkLookAndFeel::drawLinearSlider(
    juce::Graphics& g, int x, int y, int width, int height,
    float sliderPos, float minSliderPos, float maxSliderPos,
    juce::Slider::SliderStyle style, juce::Slider& slider)
{
    auto trackWidth = juce::jmin(6.0f, (float)height * 0.25f);
    
    juce::Point<float> startPoint(x + width * 0.5f, y + height - 4.0f);
    juce::Point<float> endPoint(startPoint.x, y + 4.0f);
    
    // Background track
    juce::Path backgroundTrack;
    backgroundTrack.startNewSubPath(startPoint);
    backgroundTrack.lineTo(endPoint);
    g.setColour(juce::Colour(0xff0f0f0f));
    g.strokePath(backgroundTrack, juce::PathStrokeType(trackWidth, juce::PathStrokeType::curved,
                                                        juce::PathStrokeType::rounded));
    
    // Value track (orange with glow)
    juce::Path valueTrack;
    auto sliderY = y + (1.0f - sliderPos) * (height - 8.0f) + 4.0f;
    valueTrack.startNewSubPath(startPoint);
    valueTrack.lineTo(startPoint.x, sliderY);
    
    // Glow
    g.setColour(juce::Colour(0x40ff8c42));
    g.strokePath(valueTrack, juce::PathStrokeType(trackWidth + 4.0f, juce::PathStrokeType::curved,
                                                   juce::PathStrokeType::rounded));
    // Main track
    g.setColour(juce::Colour(0xffff8c42));
    g.strokePath(valueTrack, juce::PathStrokeType(trackWidth, juce::PathStrokeType::curved,
                                                   juce::PathStrokeType::rounded));
    
    // Thumb
    auto thumbWidth = trackWidth * 3.0f;
    g.setColour(juce::Colour(0xffff8c42));
    g.fillEllipse(juce::Rectangle<float>(thumbWidth, thumbWidth).withCentre({startPoint.x, sliderY}));
    
    // Inner circle
    g.setColour(juce::Colour(0xff2a2a2a));
    g.fillEllipse(juce::Rectangle<float>(thumbWidth * 0.5f, thumbWidth * 0.5f)
                 .withCentre({startPoint.x, sliderY}));
}

void SimpleDelayAudioProcessorEditor::DarkLookAndFeel::drawButtonBackground(
    juce::Graphics& g, juce::Button& button, const juce::Colour& backgroundColour,
    bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown)
{
    auto bounds = button.getLocalBounds().toFloat().reduced(2.0f);
    
    // Draw as toggle switch
    auto switchWidth = bounds.getWidth();
    auto switchHeight = bounds.getHeight();
    auto trackHeight = switchHeight * 0.5f;
    auto trackBounds = bounds.withSizeKeepingCentre(switchWidth, trackHeight);
    
    // Track background with inner shadow
    g.setColour(juce::Colour(0xff0a0a0a));
    g.fillRoundedRectangle(trackBounds, trackHeight * 0.5f);
    
    g.setColour(juce::Colour(0xff1a1a1a));
    g.fillRoundedRectangle(trackBounds.reduced(1), trackHeight * 0.5f);
    
    // LED glow effect when active
    if (button.getToggleState())
    {
        auto glowBounds = trackBounds.reduced(-3);
        g.setColour(juce::Colour(0xffd94848).withAlpha(0.2f));
        g.fillRoundedRectangle(glowBounds, trackHeight * 0.5f + 3);
        
        g.setColour(juce::Colour(0xffd94848).withAlpha(0.4f));
        g.fillRoundedRectangle(trackBounds.reduced(-1), trackHeight * 0.5f + 1);
    }
    
    // Track border
    g.setColour(juce::Colour(0xff3a3a3a));
    g.drawRoundedRectangle(trackBounds, trackHeight * 0.5f, 1.0f);
    
    // Toggle thumb
    auto thumbSize = trackHeight * 1.4f;
    auto thumbX = button.getToggleState() 
        ? trackBounds.getRight() - thumbSize * 0.6f 
        : trackBounds.getX() + thumbSize * 0.1f;
    auto thumbBounds = juce::Rectangle<float>(thumbSize, thumbSize)
        .withCentre({thumbX, trackBounds.getCentreY()});
    
    // Thumb shadow
    g.setColour(juce::Colour(0xff000000).withAlpha(0.5f));
    g.fillEllipse(thumbBounds.translated(0, 2).reduced(1));
    
    // Thumb body with gradient
    auto thumbColour = button.getToggleState() 
        ? juce::Colour(0xffd94848)  // Red when active
        : juce::Colour(0xff505050);  // Gray when inactive
    
    g.setGradientFill(juce::ColourGradient(
        thumbColour.brighter(0.3f), thumbBounds.getCentreX(), thumbBounds.getY(),
        thumbColour.darker(0.2f), thumbBounds.getCentreX(), thumbBounds.getBottom(),
        false));
    g.fillEllipse(thumbBounds);
    
    // Thumb highlight
    g.setColour(juce::Colour(0x40ffffff));
    g.fillEllipse(thumbBounds.reduced(thumbSize * 0.3f).withBottom(thumbBounds.getCentreY()));
}

void SimpleDelayAudioProcessorEditor::DarkLookAndFeel::drawLabel(juce::Graphics& g, juce::Label& label)
{
    g.fillAll(label.findColour(juce::Label::backgroundColourId));
    
    // If this is a slider value label (attached to slider as textbox)
    if (label.getAttachedComponent() != nullptr)
    {
        auto bounds = label.getLocalBounds().toFloat();
        
        // Rounded background with gradient
        g.setGradientFill(juce::ColourGradient(
            juce::Colour(0xff0a0a0a), bounds.getCentreX(), bounds.getY(),
            juce::Colour(0xff1a1a1a), bounds.getCentreX(), bounds.getBottom(),
            false));
        g.fillRoundedRectangle(bounds, 3.0f);
        
        // Subtle border
        g.setColour(juce::Colour(0xff2a2a2a));
        g.drawRoundedRectangle(bounds.reduced(0.5f), 3.0f, 1.0f);
        
        // Inner glow
        g.setColour(juce::Colour(0x20d94848));
        g.fillRoundedRectangle(bounds.reduced(1), 2.0f);
    }
    
    if (!label.isBeingEdited())
    {
        auto alpha = label.isEnabled() ? 1.0f : 0.5f;
        auto textArea = label.getLocalBounds();
        
        g.setColour(label.findColour(juce::Label::textColourId).withMultipliedAlpha(alpha));
        g.setFont(label.getFont());
        g.drawText(label.getText(), textArea, label.getJustificationType(),
                   true);
    }
}

//==============================================================================
SimpleDelayAudioProcessorEditor::SimpleDelayAudioProcessorEditor (SimpleDelayAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p), visualizer(p)
{
    // Apply dark look and feel
    setLookAndFeel(&darkLookAndFeel);
    
    // Add visualizer first so it's behind controls if needed (though we'll place it below)
    addAndMakeVisible(visualizer);
    
    // Configure delay mode toggle switch (MS/Beats)
    delayModeButton.setButtonText("");
    delayModeButton.setClickingTogglesState(true);
    delayModeButton.onClick = [this]() { updateDelayControls(); };
    addAndMakeVisible(delayModeButton);
    
    // Configure ping pong toggle switch
    pingPongButton.setButtonText("");
    pingPongButton.setClickingTogglesState(true);
    addAndMakeVisible(pingPongButton);
    
    // Configure all sliders (same size, rotary style)
    configureSlider(delayTimeSlider, delayTimeLabel, "TIME");
    configureSlider(beatDivisionSlider, beatDivisionLabel, "BEAT");
    configureSlider(feedbackSlider, feedbackLabel, "FEEDBACK");
    configureSlider(mixSlider, mixLabel, "MIX");
    configureSlider(outputGainSlider, outputGainLabel, "GAIN");
    
    // Beat division slider shows discrete values (1-11 for the beat divisions)
    beatDivisionSlider.setRange(1, 11, 1);  // Discrete steps
    beatDivisionSlider.setTextValueSuffix("");
    
    // Create parameter attachments
    delayTimeAttachment.reset(new juce::AudioProcessorValueTreeState::SliderAttachment(
        audioProcessor.getParameters(), "delayTime", delayTimeSlider));
    
    delayModeAttachment.reset(new juce::AudioProcessorValueTreeState::ButtonAttachment(
        audioProcessor.getParameters(), "delayMode", delayModeButton));
    
    pingPongAttachment.reset(new juce::AudioProcessorValueTreeState::ButtonAttachment(
        audioProcessor.getParameters(), "pingPong", pingPongButton));
    
    beatDivisionAttachment.reset(new juce::AudioProcessorValueTreeState::SliderAttachment(
        audioProcessor.getParameters(), "delayBeats", beatDivisionSlider));
    
    feedbackAttachment.reset(new juce::AudioProcessorValueTreeState::SliderAttachment(
        audioProcessor.getParameters(), "feedback", feedbackSlider));
    
    mixAttachment.reset(new juce::AudioProcessorValueTreeState::SliderAttachment(
        audioProcessor.getParameters(), "mix", mixSlider));
    
    outputGainAttachment.reset(new juce::AudioProcessorValueTreeState::SliderAttachment(
        audioProcessor.getParameters(), "outputGain", outputGainSlider));
    
    // Initial UI state
    updateDelayControls();
    
    // Set editor size - wider to accommodate controls with proper margins
    setSize (700, 400);
}

SimpleDelayAudioProcessorEditor::~SimpleDelayAudioProcessorEditor()
{
    setLookAndFeel(nullptr);
}

//==============================================================================
void SimpleDelayAudioProcessorEditor::configureSlider(juce::Slider& slider, juce::Label& label, 
                                                       const juce::String& labelText)
{
    // Configure slider
    slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 70, 18);
    slider.setPopupDisplayEnabled(true, true, this);
    addAndMakeVisible(slider);
    
    // Configure label - Replika-style clean text
    label.setText(labelText, juce::dontSendNotification);
    label.setJustificationType(juce::Justification::centred);
    label.setFont(juce::Font(12.0f, juce::Font::plain));  // Cleaner, less bold
    label.setColour(juce::Label::textColourId, juce::Colour(0xffc0c0c0));
    addAndMakeVisible(label);
}

void SimpleDelayAudioProcessorEditor::updateDelayControls()
{
    bool isBeats = delayModeButton.getToggleState();
    
    delayTimeSlider.setVisible(!isBeats);
    delayTimeLabel.setVisible(!isBeats);
    
    beatDivisionSlider.setVisible(isBeats);
    beatDivisionLabel.setVisible(isBeats);
}

void SimpleDelayAudioProcessorEditor::paint (juce::Graphics& g)
{
    auto bounds = getLocalBounds();
    
    // Base gradient - deep black
    g.setGradientFill(juce::ColourGradient(
        juce::Colour(0xff0a0a0a), 0.0f, 0.0f,
        juce::Colour(0xff1a1a1a), 0.0f, (float)getHeight(),
        false));
    g.fillAll();
    
    // Custom background texture if loaded
    if (darkLookAndFeel.backgroundTexture.isValid())
    {
        g.setOpacity(1.0f);
        g.drawImage(darkLookAndFeel.backgroundTexture, bounds.toFloat(), 
            juce::RectanglePlacement::fillDestination);
    }
    else
    {
        // Fallback gradient if no image
        g.setGradientFill(juce::ColourGradient(
            juce::Colour(0xff1a1a1a), 0.0f, 0.0f,
            juce::Colour(0xff050505), 0.0f, (float)getHeight(),
            false));
        g.fillAll();
    }
    
    // Title area with logo
    auto titleBounds = juce::Rectangle<int>(20, 15, getWidth() - 40, 30);
    
    // Draw logo if loaded
    if (darkLookAndFeel.logoImage.isValid())
    {
        // Bigger logo (was 40x40)
        auto logoBounds = juce::Rectangle<int>(20, 10, 50, 50);
        g.drawImage(darkLookAndFeel.logoImage, logoBounds.toFloat(), 
            juce::RectanglePlacement::centred | juce::RectanglePlacement::onlyReduceInSize);
        titleBounds = titleBounds.withX(80); // Adjusted text offset
    }
    
    // Main title
    g.setColour(juce::Colour(0xfff0f0f0));
    g.setFont(juce::Font(24.0f, juce::Font::bold));
    g.drawText("NULL DELAY", titleBounds, 
               juce::Justification::centredLeft, true);
    
    // Version
    g.setColour(juce::Colour(0xff808080));
    g.setFont(juce::Font(10.0f, juce::Font::plain));
    g.drawText("v1.0", juce::Rectangle<int>(getWidth() - 60, 15, 40, 30),
               juce::Justification::centredRight, true);
    
    // Toggle switch labels
    g.setColour(juce::Colour(0xffc0c0c0));
    g.setFont(juce::Font(10.0f, juce::Font::plain));
    
    auto delayModeBounds = delayModeButton.getBounds();
    g.drawText("MS", delayModeBounds.getX() - 22, delayModeBounds.getY(), 20, delayModeBounds.getHeight(),
               juce::Justification::centredRight, true);
    g.drawText("BEAT", delayModeBounds.getRight() + 2, delayModeBounds.getY(), 28, delayModeBounds.getHeight(),
               juce::Justification::centredLeft, true);
    
    auto pingPongBounds = pingPongButton.getBounds();
    g.drawText("STEREO", pingPongBounds.getX() - 38, pingPongBounds.getY(), 36, pingPongBounds.getHeight(),
               juce::Justification::centredRight, true);
    g.drawText("PING", pingPongBounds.getRight() + 2, pingPongBounds.getY(), 28, pingPongBounds.getHeight(),
               juce::Justification::centredLeft, true);
}

void SimpleDelayAudioProcessorEditor::resized()
{
    auto bounds = getLocalBounds();
    
    // Title area
    bounds.removeFromTop(60);
    
    auto workArea = bounds.reduced(0, 15);
    
    // EchoBoy-style layout: All knobs same size with equal spacing
    const int knobSize = 130;     // Bigger knobs as requested
    const int spacing = 35;       // Slightly reduced spacing to fit bigger knobs
    const int labelHeight = 18;
    const int toggleHeight = 20;  // Height for each stacked toggle
    const int toggleWidth = 60;
    const int gapBetweenToggles = 4;  // Small gap between stacked toggles
    const int gapBetweenToggleAndLabel = 6;
    const int gapBetweenLabelAndKnob = 3;
    
    // Calculate total width for 4 knobs: Time/Beat, Feedback, Mix, Gain
    int totalWidth = (knobSize * 4) + (spacing * 3);
    
    // Calculate total height needed
    int totalHeight = (toggleHeight * 2) + gapBetweenToggles + gapBetweenToggleAndLabel + 
                      labelHeight + gapBetweenLabelAndKnob + knobSize + 20 + 100; // Added 100 for visualizer
    
    // Calculate starting X position to center horizontally in full window (700px)
    int startX = (getWidth() - totalWidth) / 2;
    int startY = workArea.getY();
    
    // Create control area with explicit positioning
    auto controlArea = juce::Rectangle<int>(startX, startY, totalWidth, totalHeight - 100);
    
    // Helper lambda to create a knob with optional stacked toggles and label above
    auto createKnobWithToggles = [&](juce::Slider& slider, juce::Label& label, 
                                      juce::TextButton* toggle1, juce::TextButton* toggle2, int width) {
        auto area = controlArea.removeFromLeft(width);
        
        // First toggle at top (if provided)
        if (toggle1 != nullptr)
        {
            toggle1->setBounds(area.removeFromTop(toggleHeight).withSizeKeepingCentre(toggleWidth, toggleHeight));
        }
        else
        {
            area.removeFromTop(toggleHeight);  // Reserve space for alignment
        }
        
        // Second toggle below first (if provided)
        if (toggle2 != nullptr)
        {
            area.removeFromTop(gapBetweenToggles);
            toggle2->setBounds(area.removeFromTop(toggleHeight).withSizeKeepingCentre(toggleWidth, toggleHeight));
        }
        else
        {
            area.removeFromTop(gapBetweenToggles + toggleHeight);  // Reserve space for alignment
        }
        
        area.removeFromTop(gapBetweenToggleAndLabel);
        
        // Label
        label.setBounds(area.removeFromTop(labelHeight));
        area.removeFromTop(gapBetweenLabelAndKnob);
        
        // Knob
        slider.setBounds(area.removeFromTop(knobSize));
    };
    
    // Time knob (MS mode) with BOTH toggles stacked vertically
    createKnobWithToggles(delayTimeSlider, delayTimeLabel, &delayModeButton, &pingPongButton, knobSize);
    
    // Beat knob (Beats mode) - same position as Time
    beatDivisionSlider.setBounds(delayTimeSlider.getBounds());
    beatDivisionLabel.setBounds(delayTimeLabel.getBounds());
    
    controlArea.removeFromLeft(spacing);
    
    // Feedback knob (no toggles - they're on first knob)
    createKnobWithToggles(feedbackSlider, feedbackLabel, nullptr, nullptr, knobSize);
    
    controlArea.removeFromLeft(spacing);
    
    // Mix knob (no toggles)
    createKnobWithToggles(mixSlider, mixLabel, nullptr, nullptr, knobSize);
    
    controlArea.removeFromLeft(spacing);
    
    // Gain knob (no toggles)
    createKnobWithToggles(outputGainSlider, outputGainLabel, nullptr, nullptr, knobSize);
    
    // Place visualizer at the bottom
    visualizer.setBounds(20, getHeight() - 110, getWidth() - 40, 90);
}

//==============================================================================
// DelayVisualizer Implementation
//==============================================================================
void SimpleDelayAudioProcessorEditor::DelayVisualizer::paint(juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();
    auto width = bounds.getWidth();
    auto height = bounds.getHeight();
    auto centerY = height * 0.5f;
    
    // Get current parameters
    auto* tree = &processor.getParameters();
    float feedback = *tree->getRawParameterValue("feedback");
    float mix = *tree->getRawParameterValue("mix");
    float delayTime = *tree->getRawParameterValue("delayTime");
    bool isPingPong = *tree->getRawParameterValue("pingPong") > 0.5f;
    
    // Draw background container
    g.setColour(juce::Colour(0xff151515));
    g.fillRoundedRectangle(bounds.reduced(10, 5), 8.0f);
    g.setColour(juce::Colour(0xff2a2a2a));
    g.drawRoundedRectangle(bounds.reduced(10, 5), 8.0f, 1.0f);
    
    // Clip to container
    g.reduceClipRegion(bounds.reduced(12, 7).toNearestInt());
    
    // Draw "Time Tunnel" grid
    g.setColour(juce::Colour(0xff2a2a2a));
    for (int i = 0; i < 10; ++i)
    {
        float x = (float)i * (width / 10.0f) + (animationPhase * (width / 10.0f));
        if (x > width) x -= width;
        g.drawVerticalLine((int)x, 0.0f, height);
    }
    g.drawHorizontalLine((int)centerY, 0.0f, width);
    
    // Draw echoes
    int numEchoes = 16;
    float spacing = width / (float)(numEchoes + 2);
    float startX = spacing;
    
    // Base color (Cyan/Blue)
    auto baseColour = juce::Colour(0xff4aa3df);
    
    for (int i = 0; i < numEchoes; ++i)
    {
        // Calculate amplitude decay
        float decay = std::pow(feedback, (float)i);
        if (decay < 0.01f) break;
        
        // Calculate position with animation
        // Echoes move right as time passes? Or just static representation?
        // Let's make them static but pulse with the phase
        float x = startX + (i * spacing);
        
        // Height based on mix and decay
        float amp = decay * mix * 0.8f; // Scale factor
        float barHeight = height * 0.8f * amp;
        
        // Ping Pong offset
        float yOffset = 0.0f;
        if (isPingPong && (i % 2 != 0))
        {
            yOffset = barHeight * 0.2f; // Offset odd echoes
        }
        
        // Draw bar
        auto barBounds = juce::Rectangle<float>(x - 3, centerY - (barHeight * 0.5f) + yOffset, 6, barHeight);
        
        // Color gradient based on index and phase
        float alpha = 1.0f - ((float)i / numEchoes);
        
        // Pulse effect
        float pulse = std::sin((animationPhase * juce::MathConstants<float>::twoPi) - (i * 0.5f));
        pulse = (pulse + 1.0f) * 0.5f; // 0..1
        
        auto colour = baseColour.withAlpha(alpha * (0.7f + 0.3f * pulse));
        
        if (isPingPong && (i % 2 != 0))
        {
            colour = juce::Colour(0xffd94848).withAlpha(alpha * (0.7f + 0.3f * pulse)); // Red for right channel
        }
        
        g.setColour(colour);
        g.fillRoundedRectangle(barBounds, 3.0f);
        
        // Glow
        g.setColour(colour.withAlpha(0.3f));
        g.fillRoundedRectangle(barBounds.expanded(2, 2), 4.0f);
    }
}
