/*
  ==============================================================================

    Custom LookAndFeel for elegant rotary slider appearance.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

class CustomLookAndFeel : public juce::LookAndFeel_V4
{
public:
    CustomLookAndFeel()
    {
        setColour (juce::Slider::rotarySliderFillColourId, juce::Colour (0xff6ba3d0));
        setColour (juce::Slider::rotarySliderOutlineColourId, juce::Colour (0xff383838));
        setColour (juce::Slider::textBoxOutlineColourId, juce::Colour (0xff383838));
        setColour (juce::Slider::textBoxBackgroundColourId, juce::Colour (0xff2a2a2a));
        setColour (juce::Slider::textBoxTextColourId, juce::Colour (0xffc8c8c8));
    }

    void drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                          float sliderPos, const float rotaryStartAngle, const float rotaryEndAngle,
                          juce::Slider& slider) override
    {
        const float radius = juce::jmin (width, height) * 0.5f - 2.0f;
        const float centerX = x + width * 0.5f;
        const float centerY = y + height * 0.5f;
        const float angle = rotaryStartAngle + (rotaryEndAngle - rotaryStartAngle) * sliderPos;

        // Draw base circle (background)
        juce::Colour baseCircleColour (0xff262626);
        g.setColour (baseCircleColour);
        g.fillEllipse (centerX - radius, centerY - radius, radius * 2.0f, radius * 2.0f);

        // Draw circle outline
        juce::Colour outlineColour (0xff404040);
        g.setColour (outlineColour);
        g.drawEllipse (centerX - radius, centerY - radius, radius * 2.0f, radius * 2.0f, 1.5f);

        // Draw indicator line
        const float lineLength = radius * 0.75f;
        const float lineWidth = 2.5f;
        const float lineStartRadius = radius * 0.25f;

        float lineStartX = centerX + std::cos (angle - juce::MathConstants<float>::halfPi) * lineStartRadius;
        float lineStartY = centerY + std::sin (angle - juce::MathConstants<float>::halfPi) * lineStartRadius;
        float lineEndX = centerX + std::cos (angle - juce::MathConstants<float>::halfPi) * lineLength;
        float lineEndY = centerY + std::sin (angle - juce::MathConstants<float>::halfPi) * lineLength;

        juce::Colour fillColour = slider.isMouseOverOrDragging() ? juce::Colour (0xff7eb8e8)
                                                                   : juce::Colour (0xff6ba3d0);
        g.setColour (fillColour);
        g.drawLine (lineStartX, lineStartY, lineEndX, lineEndY, lineWidth);

        // Draw center knob dot
        juce::Colour centerDotColour (0xff808080);
        g.setColour (centerDotColour);
        const float dotRadius = radius * 0.15f;
        g.fillEllipse (centerX - dotRadius, centerY - dotRadius, dotRadius * 2.0f, dotRadius * 2.0f);
    }

private:
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (CustomLookAndFeel)
};
