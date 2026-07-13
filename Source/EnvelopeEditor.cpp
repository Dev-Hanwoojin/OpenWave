#include "EnvelopeEditor.h"

namespace
{
    constexpr float hitRadiusPixels = 10.0f;

    // Mirrors CurveEnvelope::applyCurve in PluginProcessor.h so the drawn curve matches
    // what the audio engine actually renders.
    float applyCurve (float t, float curveParam)
    {
        const float exponent = std::pow (2.0f, -curveParam * 2.0f);
        return std::pow (juce::jlimit (0.0f, 1.0f, t), exponent);
    }
}

EnvelopeEditor::EnvelopeEditor (juce::AudioProcessorValueTreeState& apvtsIn,
                                const juce::String& attackId, const juce::String& decayId,
                                const juce::String& sustainId, const juce::String& releaseId,
                                const juce::String& attackCurveId, const juce::String& decayCurveId,
                                const juce::String& releaseCurveId)
    : apvts (apvtsIn)
{
    attackParam       = apvts.getParameter (attackId);
    decayParam        = apvts.getParameter (decayId);
    sustainParam      = apvts.getParameter (sustainId);
    releaseParam      = apvts.getParameter (releaseId);
    attackCurveParam  = apvts.getParameter (attackCurveId);
    decayCurveParam   = apvts.getParameter (decayCurveId);
    releaseCurveParam = apvts.getParameter (releaseCurveId);

    startTimerHz (30); // catches host/automation-driven changes and repaints
}

EnvelopeEditor::~EnvelopeEditor()
{
    stopTimer();
}

void EnvelopeEditor::computeZones()
{
    auto b = getLocalBounds().toFloat().reduced (4.0f);
    const float totalW = b.getWidth();

    attackZone  = b.removeFromLeft (totalW * 0.25f);
    decayZone   = b.removeFromLeft (totalW * 0.25f);
    sustainZone = b.removeFromLeft (totalW * 0.20f);
    releaseZone = b;
}

juce::Point<float> EnvelopeEditor::attackPoint() const
{
    const float norm = attackParam->getValue();
    return { attackZone.getX() + norm * attackZone.getWidth(), attackZone.getY() };
}

juce::Point<float> EnvelopeEditor::decaySustainPoint() const
{
    const float normX = decayParam->getValue();
    const float sustainLevel = sustainParam->getValue();
    const float y = decayZone.getBottom() - sustainLevel * decayZone.getHeight();
    return { decayZone.getX() + normX * decayZone.getWidth(), y };
}

juce::Point<float> EnvelopeEditor::sustainEndPoint() const
{
    return { sustainZone.getRight(), decaySustainPoint().y };
}

juce::Point<float> EnvelopeEditor::releasePoint() const
{
    const float normX = releaseParam->getValue();
    return { releaseZone.getX() + normX * releaseZone.getWidth(), releaseZone.getBottom() };
}

juce::Point<float> EnvelopeEditor::curveHandlePoint (juce::Point<float> segmentStart, juce::Point<float> segmentEnd,
                                                      const juce::RangedAudioParameter& curveParam) const
{
    const auto mid = (segmentStart + segmentEnd) * 0.5f;
    // curveParam is normalised 0..1 for a -1..1 range parameter; recentre to -1..1.
    const float curveValue = curveParam.getValue() * 2.0f - 1.0f;
    return { mid.x, mid.y - curveValue * maxCurveHandleBend };
}

void EnvelopeEditor::addCurvedSegment (juce::Path& path, juce::Point<float> start, juce::Point<float> end, float curveValue) const
{
    // X (time) must advance linearly; only Y (envelope level) follows the shaped curve.
    // Warping both x and y together would just re-parameterise points along the same
    // straight line - never actually bowing it.
    constexpr int steps = 24;
    for (int i = 1; i <= steps; ++i)
    {
        const float t = static_cast<float> (i) / static_cast<float> (steps);
        const float shapedY = applyCurve (t, curveValue);
        const float x = start.x + (end.x - start.x) * t;
        const float y = start.y + (end.y - start.y) * shapedY;
        path.lineTo ({ x, y });
    }
}

void EnvelopeEditor::mouseDown (const juce::MouseEvent& event)
{
    const auto pos = event.position;

    const auto attackCurveHandle  = curveHandlePoint ({ attackZone.getX(), attackZone.getBottom() }, attackPoint(), *attackCurveParam);
    const auto decayCurveHandle   = curveHandlePoint (attackPoint(), decaySustainPoint(), *decayCurveParam);
    const auto releaseCurveHandle = curveHandlePoint (sustainEndPoint(), releasePoint(), *releaseCurveParam);

    if (pos.getDistanceFrom (attackPoint()) <= hitRadiusPixels)
    {
        dragging = DragTarget::Attack;
        attackParam->beginChangeGesture();
    }
    else if (pos.getDistanceFrom (decaySustainPoint()) <= hitRadiusPixels)
    {
        dragging = DragTarget::DecaySustain;
        decayParam->beginChangeGesture();
        sustainParam->beginChangeGesture();
    }
    else if (pos.getDistanceFrom (releasePoint()) <= hitRadiusPixels)
    {
        dragging = DragTarget::Release;
        releaseParam->beginChangeGesture();
    }
    else if (pos.getDistanceFrom (attackCurveHandle) <= hitRadiusPixels)
    {
        dragging = DragTarget::AttackCurve;
        attackCurveParam->beginChangeGesture();
    }
    else if (pos.getDistanceFrom (decayCurveHandle) <= hitRadiusPixels)
    {
        dragging = DragTarget::DecayCurve;
        decayCurveParam->beginChangeGesture();
    }
    else if (pos.getDistanceFrom (releaseCurveHandle) <= hitRadiusPixels)
    {
        dragging = DragTarget::ReleaseCurve;
        releaseCurveParam->beginChangeGesture();
    }
}

void EnvelopeEditor::mouseDrag (const juce::MouseEvent& event)
{
    const auto pos = event.position;

    if (dragging == DragTarget::Attack)
    {
        const float norm = juce::jlimit (0.0f, 1.0f, (pos.x - attackZone.getX()) / attackZone.getWidth());
        attackParam->setValueNotifyingHost (norm);
    }
    else if (dragging == DragTarget::DecaySustain)
    {
        const float normX = juce::jlimit (0.0f, 1.0f, (pos.x - decayZone.getX()) / decayZone.getWidth());
        const float normY = juce::jlimit (0.0f, 1.0f, (decayZone.getBottom() - pos.y) / decayZone.getHeight());
        decayParam->setValueNotifyingHost (normX);
        sustainParam->setValueNotifyingHost (normY);
    }
    else if (dragging == DragTarget::Release)
    {
        const float norm = juce::jlimit (0.0f, 1.0f, (pos.x - releaseZone.getX()) / releaseZone.getWidth());
        releaseParam->setValueNotifyingHost (norm);
    }
    else if (dragging == DragTarget::AttackCurve || dragging == DragTarget::DecayCurve || dragging == DragTarget::ReleaseCurve)
    {
        const juce::Point<float> segStart = (dragging == DragTarget::AttackCurve)
            ? juce::Point<float> (attackZone.getX(), attackZone.getBottom())
            : (dragging == DragTarget::DecayCurve ? attackPoint() : sustainEndPoint());
        const juce::Point<float> segEnd = (dragging == DragTarget::AttackCurve)
            ? attackPoint()
            : (dragging == DragTarget::DecayCurve ? decaySustainPoint() : releasePoint());

        const auto mid = (segStart + segEnd) * 0.5f;
        const float curveValue = juce::jlimit (-1.0f, 1.0f, (mid.y - pos.y) / maxCurveHandleBend);
        const float norm = (curveValue + 1.0f) * 0.5f; // back to 0..1 parameter space

        auto* target = (dragging == DragTarget::AttackCurve) ? attackCurveParam
                     : (dragging == DragTarget::DecayCurve)  ? decayCurveParam
                                                              : releaseCurveParam;
        target->setValueNotifyingHost (norm);
    }

    repaint();
}

void EnvelopeEditor::mouseUp (const juce::MouseEvent&)
{
    if (dragging == DragTarget::Attack)             attackParam->endChangeGesture();
    else if (dragging == DragTarget::DecaySustain)  { decayParam->endChangeGesture(); sustainParam->endChangeGesture(); }
    else if (dragging == DragTarget::Release)       releaseParam->endChangeGesture();
    else if (dragging == DragTarget::AttackCurve)   attackCurveParam->endChangeGesture();
    else if (dragging == DragTarget::DecayCurve)    decayCurveParam->endChangeGesture();
    else if (dragging == DragTarget::ReleaseCurve)  releaseCurveParam->endChangeGesture();

    dragging = DragTarget::None;
}

void EnvelopeEditor::paint (juce::Graphics& g)
{
    computeZones();

    auto bounds = getLocalBounds().toFloat();
    g.setColour (juce::Colours::black.withAlpha (0.3f));
    g.fillRect (bounds);

    const auto start = juce::Point<float> (attackZone.getX(), attackZone.getBottom());
    const auto a = attackPoint();
    const auto d = decaySustainPoint();
    const auto s = sustainEndPoint();
    const auto r = releasePoint();

    const float attackCurveValue  = attackCurveParam->getValue() * 2.0f - 1.0f;
    const float decayCurveValue   = decayCurveParam->getValue() * 2.0f - 1.0f;
    const float releaseCurveValue = releaseCurveParam->getValue() * 2.0f - 1.0f;

    juce::Path path;
    path.startNewSubPath (start);
    addCurvedSegment (path, start, a, attackCurveValue);
    addCurvedSegment (path, a, d, decayCurveValue);
    path.lineTo (s); // flat sustain hold, no curve
    addCurvedSegment (path, s, r, releaseCurveValue);

    g.setColour (juce::Colours::orange);
    g.strokePath (path, juce::PathStrokeType (1.5f));

    for (auto p : { a, d, r })
        g.fillEllipse (juce::Rectangle<float> (7.0f, 7.0f).withCentre (p));

    g.setColour (juce::Colours::white.withAlpha (0.7f));
    for (auto p : { curveHandlePoint (start, a, *attackCurveParam),
                    curveHandlePoint (a, d, *decayCurveParam),
                    curveHandlePoint (s, r, *releaseCurveParam) })
        g.fillEllipse (juce::Rectangle<float> (5.0f, 5.0f).withCentre (p));

    g.setColour (juce::Colours::white.withAlpha (0.4f));
    g.drawRect (bounds, 1.0f);
}

void EnvelopeEditor::resized()
{
    computeZones();
}
