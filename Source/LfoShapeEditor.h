#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <atomic>
#include <functional>
#include <vector>

// A small draggable point-editor for drawing a custom one-cycle LFO shape,
// similar to Serum's freeform LFO editor. Point x/y edits happen on the
// message thread; the resulting lookup table is pushed into the given
// atomic<float> array (owned by the audio processor) so the audio thread
// can read it lock-free.
class LfoShapeEditor : public juce::Component,
                        public juce::SettableTooltipClient
{
public:
    LfoShapeEditor (std::atomic<float>* tableToWrite, int tableSizeIn);

    // Fired as soon as the user starts drawing/dragging a point, so the owning editor can
    // switch its waveform dropdown to "Custom" - otherwise the drawn shape is written to the
    // table but never actually selected as the audio source.
    std::function<void()> onDraw;

    void paint (juce::Graphics&) override;
    void resized() override;
    void mouseDown (const juce::MouseEvent& event) override;
    void mouseDrag (const juce::MouseEvent& event) override;
    void mouseDoubleClick (const juce::MouseEvent& event) override;

private:
    struct ShapePoint { float x; float y; };

    std::atomic<float>* table = nullptr;
    int tableSize = 0;

    std::vector<ShapePoint> points;
    int draggingIndex = -1;

    void sortPoints();
    void updateTable();
    juce::Point<float> toScreen (ShapePoint p) const;
    ShapePoint toShapePoint (juce::Point<float> screenPos) const;
    int findNearestPointIndex (juce::Point<float> screenPos) const;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (LfoShapeEditor)
};
