/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
NewProjectAudioProcessorEditor::NewProjectAudioProcessorEditor (NewProjectAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    auto setupSlider = [this] (juce::Slider& slider)
    {
        slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 50, 20);
        slider.setLookAndFeel (&customLookAndFeel);
    };

    setupSlider (driveSlider);
    setupSlider (feelSlider);
    setupSlider (driftSlider);
    setupSlider (memorySlider);
    setupSlider (toneSlider);
    setupSlider (mixSlider);
    setupSlider (outputGainSlider);

    addAndMakeVisible (driveSlider);
    addAndMakeVisible (feelSlider);
    addAndMakeVisible (driftSlider);
    addAndMakeVisible (memorySlider);
    addAndMakeVisible (toneSlider);
    addAndMakeVisible (mixSlider);
    addAndMakeVisible (outputGainSlider);

    driveAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.getValueTreeState(), "drive", driveSlider);
    feelAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.getValueTreeState(), "feel", feelSlider);
    driftAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.getValueTreeState(), "drift", driftSlider);
    memoryAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.getValueTreeState(), "memory", memorySlider);
    toneAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.getValueTreeState(), "tone", toneSlider);
    mixAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.getValueTreeState(), "mix", mixSlider);
    outputGainAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.getValueTreeState(), "outputGain", outputGainSlider);

    setSize (defaultWidth, defaultHeight);
    
    // Enable resizable UI with 75%-150% size scaling
    const int minWidth = static_cast<int>(defaultWidth * 0.75f);
    const int minHeight = static_cast<int>(defaultHeight * 0.75f);
    const int maxWidth = static_cast<int>(defaultWidth * 1.5f);
    const int maxHeight = static_cast<int>(defaultHeight * 1.5f);
    
    setResizable (true, true);
    setResizeLimits (minWidth, minHeight, maxWidth, maxHeight);
}

NewProjectAudioProcessorEditor::~NewProjectAudioProcessorEditor()
{
}

//==============================================================================
void NewProjectAudioProcessorEditor::paint (juce::Graphics& g)
{
    // Dark modern background
    juce::Colour darkBg (0xff1e1e1e);
    g.fillAll (darkBg);

    // Soft text color (slightly off-white for reduced glare)
    juce::Colour softText (0xffc8c8c8);
    juce::Colour accentText (0xffa0a8c0);

    g.setFont (juce::FontOptions (11.0f));
    g.setColour (softText);

    const auto width = getWidth();
    const auto height = getHeight();
    const float padding = 0.05f * height;
    const float rowSpacing = 0.08f * height;
    const float labelOffset = 5.0f;

    // Calculate positions (mirrored from resized())
    const float topRowY = padding;
    const float middleRowY = topRowY + (0.35f * height) + rowSpacing;
    const float bottomRowY = middleRowY + (0.25f * height) + rowSpacing;

    const float largeDiameter = 0.25f * height;
    const float smallDiameter = 0.2f * height;
    const float bottomDiameter = 0.18f * height;

    // Draw labels for large center knobs
    juce::Rectangle<float> driveRect (width * 0.25f - largeDiameter * 0.5f, topRowY, largeDiameter, largeDiameter);
    juce::Rectangle<float> feelRect (width * 0.75f - largeDiameter * 0.5f, topRowY, largeDiameter, largeDiameter);

    g.drawText ("Drive", driveRect.withY (driveRect.getY() - labelOffset - 12.0f).withHeight (12.0f),
                juce::Justification::centred);
    g.drawText ("Feel", feelRect.withY (feelRect.getY() - labelOffset - 12.0f).withHeight (12.0f),
                juce::Justification::centred);

    // Draw labels for smaller side knobs
    juce::Rectangle<float> driftRect (width * 0.167f - smallDiameter * 0.5f, middleRowY, smallDiameter, smallDiameter);
    juce::Rectangle<float> memoryRect (width * 0.833f - smallDiameter * 0.5f, middleRowY, smallDiameter, smallDiameter);

    g.drawText ("Drift", driftRect.withY (driftRect.getY() - labelOffset - 12.0f).withHeight (12.0f),
                juce::Justification::centred);
    g.drawText ("Memory", memoryRect.withY (memoryRect.getY() - labelOffset - 12.0f).withHeight (12.0f),
                juce::Justification::centred);

    // Draw labels for bottom row knobs
    juce::Rectangle<float> toneRect (width * 0.167f - bottomDiameter * 0.5f, bottomRowY, bottomDiameter, bottomDiameter);
    juce::Rectangle<float> mixRect (width * 0.5f - bottomDiameter * 0.5f, bottomRowY, bottomDiameter, bottomDiameter);
    juce::Rectangle<float> outputRect (width * 0.833f - bottomDiameter * 0.5f, bottomRowY, bottomDiameter, bottomDiameter);

    g.drawText ("Tone", toneRect.withY (toneRect.getY() - labelOffset - 12.0f).withHeight (12.0f),
                juce::Justification::centred);
    g.drawText ("Mix", mixRect.withY (mixRect.getY() - labelOffset - 12.0f).withHeight (12.0f),
                juce::Justification::centred);
    g.drawText ("Out Gain", outputRect.withY (outputRect.getY() - labelOffset - 12.0f).withHeight (12.0f),
                juce::Justification::centred);

    // Draw subtle divider line above bottom row
    juce::Colour dividerColour (0xff383838);
    g.setColour (dividerColour);
    float dividerY = bottomRowY - rowSpacing * 0.5f;
    g.drawHorizontalLine (static_cast<int>(dividerY), padding, width - padding);
}

void NewProjectAudioProcessorEditor::resized()
{
    const auto width = getWidth();
    const auto height = getHeight();
    const float padding = 0.05f * height;  // 5% of height for padding
    const float rowSpacing = 0.08f * height;  // 8% of height between rows

    // Calculate row Y positions
    const float topRowY = padding;
    const float middleRowY = topRowY + (0.35f * height) + rowSpacing;
    const float bottomRowY = middleRowY + (0.25f * height) + rowSpacing;

    // Large center knobs (Drive & Feel)
    const float largeDiameter = 0.25f * height;
    const float driveX = width * 0.25f - largeDiameter * 0.5f;
    const float feelX = width * 0.75f - largeDiameter * 0.5f;

    driveSlider.setBounds (static_cast<int>(driveX), static_cast<int>(topRowY),
                           static_cast<int>(largeDiameter), static_cast<int>(largeDiameter));
    feelSlider.setBounds (static_cast<int>(feelX), static_cast<int>(topRowY),
                          static_cast<int>(largeDiameter), static_cast<int>(largeDiameter));

    // Smaller left-right knobs (Drift & Memory)
    const float smallDiameter = 0.2f * height;
    const float driftX = width * 0.167f - smallDiameter * 0.5f;
    const float memoryX = width * 0.833f - smallDiameter * 0.5f;

    driftSlider.setBounds (static_cast<int>(driftX), static_cast<int>(middleRowY),
                           static_cast<int>(smallDiameter), static_cast<int>(smallDiameter));
    memorySlider.setBounds (static_cast<int>(memoryX), static_cast<int>(middleRowY),
                            static_cast<int>(smallDiameter), static_cast<int>(smallDiameter));

    // Bottom row knobs (Tone, Mix, Output Gain)
    const float bottomDiameter = 0.18f * height;
    const float toneX = width * 0.167f - bottomDiameter * 0.5f;
    const float mixX = width * 0.5f - bottomDiameter * 0.5f;
    const float outputGainX = width * 0.833f - bottomDiameter * 0.5f;

    toneSlider.setBounds (static_cast<int>(toneX), static_cast<int>(bottomRowY),
                          static_cast<int>(bottomDiameter), static_cast<int>(bottomDiameter));
    mixSlider.setBounds (static_cast<int>(mixX), static_cast<int>(bottomRowY),
                         static_cast<int>(bottomDiameter), static_cast<int>(bottomDiameter));
    outputGainSlider.setBounds (static_cast<int>(outputGainX), static_cast<int>(bottomRowY),
                                static_cast<int>(bottomDiameter), static_cast<int>(bottomDiameter));
}
