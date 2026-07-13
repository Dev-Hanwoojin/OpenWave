#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <functional>

// A read-only, live-updating view of "whatever this oscillator currently produces"
// (Basic Shapes frame at WT Pos, or the loaded wavetable's frame at WT Pos). Shown
// instead of the draggable LfoShapeEditor whenever the waveform source isn't "Custom",
// since those sources aren't directly hand-editable.
class WaveformPreview : public juce::Component,
                        public juce::SettableTooltipClient,
                        private juce::Timer
{
public:
    // sampler(normalisedPhase 0..1) must return the current sample value in -1..1.
    explicit WaveformPreview (std::function<float (double)> samplerToUse)
        : sampler (std::move (samplerToUse))
    {
        startTimerHz (30);
    }

    ~WaveformPreview() override { stopTimer(); }

    void paint (juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        g.setColour (juce::Colours::black.withAlpha (0.3f));
        g.fillRect (bounds);

        g.setColour (juce::Colours::white.withAlpha (0.15f));
        g.drawHorizontalLine (static_cast<int> (bounds.getCentreY()), 0.0f, bounds.getWidth());

        constexpr int steps = 128;
        juce::Path path;

        for (int i = 0; i <= steps; ++i)
        {
            const double t = static_cast<double> (i) / static_cast<double> (steps);
            const float value = juce::jlimit (-1.0f, 1.0f, sampler (t));
            const float x = bounds.getX() + static_cast<float> (t) * bounds.getWidth();
            const float y = bounds.getCentreY() - value * (bounds.getHeight() * 0.45f);

            if (i == 0) path.startNewSubPath (x, y);
            else        path.lineTo (x, y);
        }

        g.setColour (juce::Colours::orange);
        g.strokePath (path, juce::PathStrokeType (1.5f));

        g.setColour (juce::Colours::white.withAlpha (0.4f));
        g.drawRect (bounds, 1.0f);
    }

private:
    void timerCallback() override { repaint(); }

    std::function<float (double)> sampler;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (WaveformPreview)
};
