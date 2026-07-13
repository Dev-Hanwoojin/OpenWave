#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "PluginProcessor.h"

// A rotary Slider that can be right-clicked, or have an LfoDragHandle dropped onto it,
// to route/unroute any LFO to it - mirroring both of Serum's linking workflows. While
// connected, the knob itself is redrawn at "value + live LFO output" (instead of just
// value), so it visibly wobbles in real time, animated via a 60Hz timer (only running
// while actually connected).
class ModulatableSlider : public juce::Slider,
                           public juce::DragAndDropTarget,
                           private juce::Timer
{
public:
    ModulatableSlider (OpenwaveAudioProcessor& processorToUse, int modTargetIndex)
        : processor (processorToUse), targetIndex (modTargetIndex)
    {
        updateConnectionColour();
        startTimerHz (60);
    }

    ~ModulatableSlider() override { stopTimer(); }

    void mouseDown (const juce::MouseEvent& event) override
    {
        if (event.mods.isPopupMenu())
        {
            juce::PopupMenu menu;
            for (int lfoIdx = 0; lfoIdx < processor.getNumLfos(); ++lfoIdx)
                menu.addItem (lfoIdx + 1, "LFO " + juce::String (lfoIdx + 1), true,
                              processor.isModConnected (lfoIdx, targetIndex));

            menu.showMenuAsync (juce::PopupMenu::Options(), [this] (int result)
            {
                if (result <= 0)
                    return;

                const int lfoIdx = result - 1;
                processor.setModConnected (lfoIdx, targetIndex, ! processor.isModConnected (lfoIdx, targetIndex));
                updateConnectionColour();
            });
            return;
        }

        juce::Slider::mouseDown (event);
    }

    void updateConnectionColour()
    {
        bool anyConnected = false;
        for (int i = 0; i < processor.getNumLfos(); ++i)
            anyConnected = anyConnected || processor.isModConnected (i, targetIndex);

        setColour (juce::Slider::rotarySliderFillColourId,
                   anyConnected ? juce::Colours::orange : juce::Colours::grey);
    }

    bool isInterestedInDragSource (const SourceDetails& details) override
    {
        return details.description.toString().startsWith ("LFO");
    }

    void itemDropped (const SourceDetails& details) override
    {
        const int lfoIdx = details.description.toString().substring (3).getIntValue();
        processor.setModConnected (lfoIdx, targetIndex, true);
        updateConnectionColour();
        isDragHover = false;
        repaint();
    }

    void itemDragEnter (const SourceDetails&) override { isDragHover = true; repaint(); }
    void itemDragExit (const SourceDetails&) override { isDragHover = false; repaint(); }

    void paint (juce::Graphics& g) override
    {
        // Sum every connected LFO's live output into the knob's own displayed position,
        // so the knob visibly wobbles instead of just showing a separate indicator.
        // The 0.2 scale is a fixed visual exaggeration (LFO depth is roughly -1..1,
        // applied differently per target in the audio engine), chosen so the wobble
        // reads clearly without the knob swinging all the way to its end stops.
        double modulatedNorm = valueToProportionOfLength (getValue());
        for (int lfoIdx = 0; lfoIdx < processor.getNumLfos(); ++lfoIdx)
            if (processor.isModConnected (lfoIdx, targetIndex))
                modulatedNorm += static_cast<double> (processor.getLfoOutputValue (lfoIdx)) * 0.2;
        modulatedNorm = juce::jlimit (0.0, 1.0, modulatedNorm);

        // Use the same sub-rectangle Slider::paint() would normally hand to the
        // LookAndFeel (i.e. excluding the text box area) - using the full component
        // bounds here would draw an oversized knob overlapping the text box.
        const auto sliderBounds = getLookAndFeel().getSliderLayout (*this).sliderBounds;
        const auto rotary = getRotaryParameters();
        getLookAndFeel().drawRotarySlider (g, sliderBounds.getX(), sliderBounds.getY(),
                                           sliderBounds.getWidth(), sliderBounds.getHeight(),
                                           static_cast<float> (modulatedNorm),
                                           rotary.startAngleRadians, rotary.endAngleRadians, *this);

        if (isDragHover)
        {
            g.setColour (juce::Colours::white);
            g.drawRoundedRectangle (getLocalBounds().toFloat().reduced (1.0f), 6.0f, 2.0f);
        }
    }

private:
    void timerCallback() override
    {
        bool anyConnected = false;
        for (int i = 0; i < processor.getNumLfos(); ++i)
            anyConnected = anyConnected || processor.isModConnected (i, targetIndex);

        if (anyConnected)
            repaint();
    }

    OpenwaveAudioProcessor& processor;
    int targetIndex;
    bool isDragHover = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ModulatableSlider)
};
