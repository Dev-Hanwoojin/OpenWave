#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

// A dark, orange-accented LookAndFeel loosely inspired by Serum's colour palette.
class OpenwaveLookAndFeel : public juce::LookAndFeel_V4
{
public:
    OpenwaveLookAndFeel()
    {
        setColourScheme ({
            0xff17171b, // windowBackground
            0xff232329, // widgetBackground
            0xff232329, // menuBackground
            0xff000000, // outline
            0xffe6e6ea, // defaultText
            0xffff8c3c, // defaultFill (accent)
            0xffffffff, // highlightedText
            0xffff8c3c, // highlightedFill (accent)
            0xffe6e6ea  // menuText
        });

        setColour (juce::Slider::thumbColourId, juce::Colour (0xffff8c3c));
        setColour (juce::Slider::rotarySliderFillColourId, juce::Colour (0xffff8c3c));
        setColour (juce::Slider::rotarySliderOutlineColourId, juce::Colour (0xff2a2a30));
        setColour (juce::Slider::textBoxTextColourId, juce::Colour (0xffe6e6ea));
        setColour (juce::Slider::textBoxBackgroundColourId, juce::Colour (0xff17171b));
        setColour (juce::Slider::textBoxOutlineColourId, juce::Colour (0xff000000));
    }

    void drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                           float sliderPosProportional, float rotaryStartAngle, float rotaryEndAngle,
                           juce::Slider& slider) override
    {
        auto bounds = juce::Rectangle<int> (x, y, width, height).toFloat().reduced (4.0f);
        auto radius = juce::jmin (bounds.getWidth(), bounds.getHeight()) * 0.5f;
        auto centre = bounds.getCentre();
        auto angle = rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);
        auto arcRadius = radius - 3.0f;

        g.setColour (juce::Colour (0xff2a2a30));
        g.fillEllipse (centre.x - radius, centre.y - radius, radius * 2.0f, radius * 2.0f);

        juce::Path track;
        track.addCentredArc (centre.x, centre.y, arcRadius, arcRadius, 0.0f, rotaryStartAngle, rotaryEndAngle, true);
        g.setColour (juce::Colours::white.withAlpha (0.08f));
        g.strokePath (track, juce::PathStrokeType (3.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

        juce::Path valueArc;
        valueArc.addCentredArc (centre.x, centre.y, arcRadius, arcRadius, 0.0f, rotaryStartAngle, angle, true);
        g.setColour (slider.findColour (juce::Slider::rotarySliderFillColourId));
        g.strokePath (valueArc, juce::PathStrokeType (3.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

        juce::Path pointer;
        const float pointerLength = radius * 0.55f;
        const float pointerThickness = 2.0f;
        pointer.addRectangle (-pointerThickness * 0.5f, -radius + 5.0f, pointerThickness, pointerLength);
        pointer.applyTransform (juce::AffineTransform::rotation (angle).translated (centre));
        g.setColour (juce::Colours::white);
        g.fillPath (pointer);

        g.setColour (juce::Colours::black.withAlpha (0.6f));
        g.drawEllipse (centre.x - radius, centre.y - radius, radius * 2.0f, radius * 2.0f, 1.0f);
    }

    void drawToggleButton (juce::Graphics& g, juce::ToggleButton& button,
                           bool, bool) override
    {
        auto bounds = button.getLocalBounds().toFloat().reduced (2.0f);
        const float cornerRadius = bounds.getHeight() * 0.5f;

        g.setColour (button.getToggleState() ? juce::Colour (0xffff8c3c) : juce::Colour (0xff2a2a30));
        g.fillRoundedRectangle (bounds, cornerRadius);

        g.setColour (juce::Colours::black.withAlpha (0.5f));
        g.drawRoundedRectangle (bounds, cornerRadius, 1.0f);

        g.setColour (button.getToggleState() ? juce::Colours::black : juce::Colours::white.withAlpha (0.7f));
        g.setFont (juce::Font (juce::FontOptions (12.0f)));
        g.drawText (button.getButtonText(), bounds, juce::Justification::centred);
    }
};
