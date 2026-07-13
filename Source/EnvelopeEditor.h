#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_events/juce_events.h>

// A draggable ADSR curve editor, similar to Serum's envelope view: drag the attack
// point (horizontal), the decay/sustain point (horizontal = decay time, vertical =
// sustain level), or the release point (horizontal) to change timing, or drag the
// small curve handle in the middle of the Attack/Decay/Release segments (vertical only)
// to bend that segment from linear towards logarithmic or exponential.
// Reads/writes the given APVTS parameters directly so host automation and undo still work.
class EnvelopeEditor : public juce::Component,
                       public juce::SettableTooltipClient,
                       private juce::Timer
{
public:
    EnvelopeEditor (juce::AudioProcessorValueTreeState& apvtsIn,
                    const juce::String& attackId, const juce::String& decayId,
                    const juce::String& sustainId, const juce::String& releaseId,
                    const juce::String& attackCurveId, const juce::String& decayCurveId,
                    const juce::String& releaseCurveId);
    ~EnvelopeEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;
    void mouseDown (const juce::MouseEvent& event) override;
    void mouseDrag (const juce::MouseEvent& event) override;
    void mouseUp (const juce::MouseEvent& event) override;

private:
    enum class DragTarget { None, Attack, DecaySustain, Release, AttackCurve, DecayCurve, ReleaseCurve };

    void timerCallback() override { repaint(); }
    void computeZones();

    juce::Point<float> attackPoint() const;
    juce::Point<float> decaySustainPoint() const;
    juce::Point<float> sustainEndPoint() const;
    juce::Point<float> releasePoint() const;

    // Curve handle sits at the horizontal midpoint of a segment, offset vertically by
    // the segment's curve parameter (0 = sits on the straight line between the two ends).
    juce::Point<float> curveHandlePoint (juce::Point<float> segmentStart, juce::Point<float> segmentEnd,
                                          const juce::RangedAudioParameter& curveParam) const;

    // Draws a curved path from start to end using the shaping function the audio engine
    // applies (see CurveEnvelope::applyCurve in PluginProcessor.h).
    void addCurvedSegment (juce::Path& path, juce::Point<float> start, juce::Point<float> end, float curveValue) const;

    static constexpr float maxCurveHandleBend = 22.0f;

    juce::AudioProcessorValueTreeState& apvts;
    juce::RangedAudioParameter* attackParam;
    juce::RangedAudioParameter* decayParam;
    juce::RangedAudioParameter* sustainParam;
    juce::RangedAudioParameter* releaseParam;
    juce::RangedAudioParameter* attackCurveParam;
    juce::RangedAudioParameter* decayCurveParam;
    juce::RangedAudioParameter* releaseCurveParam;

    juce::Rectangle<float> attackZone, decayZone, sustainZone, releaseZone;
    DragTarget dragging = DragTarget::None;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (EnvelopeEditor)
};
