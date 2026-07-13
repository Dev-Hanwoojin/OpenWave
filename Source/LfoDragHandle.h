#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

// A small draggable badge representing one LFO source. Drag it onto a
// ModulatableSlider to connect that LFO to the knob, mirroring Serum's
// drag-an-LFO-onto-a-knob modulation workflow.
class LfoDragHandle : public juce::Component,
                       public juce::SettableTooltipClient
{
public:
    explicit LfoDragHandle (int lfoIndexIn) : lfoIndex (lfoIndexIn)
    {
        setMouseCursor (juce::MouseCursor::DraggingHandCursor);
        setTooltip ("Drag onto a knob to connect this LFO to it.");
    }

    void paint (juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat().reduced (1.0f);
        g.setColour (juce::Colour (0xffff8c3c));
        g.fillEllipse (bounds);
        g.setColour (juce::Colours::black.withAlpha (0.6f));
        g.drawEllipse (bounds, 1.0f);
        g.setColour (juce::Colours::black);
        g.setFont (juce::Font (juce::FontOptions (11.0f)).boldened());
        g.drawText ("L" + juce::String (lfoIndex + 1), getLocalBounds(), juce::Justification::centred);
    }

    void mouseDown (const juce::MouseEvent&) override
    {
        if (auto* container = juce::DragAndDropContainer::findParentDragContainerFor (this))
            container->startDragging ("LFO" + juce::String (lfoIndex), this);
    }

private:
    int lfoIndex;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (LfoDragHandle)
};
