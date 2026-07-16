#include "LfoShapeEditor.h"

namespace
{
    constexpr float hitRadiusPixels = 9.0f;
}

LfoShapeEditor::LfoShapeEditor (std::atomic<float>* tableToWrite, int tableSizeIn)
    : table (tableToWrite), tableSize (tableSizeIn)
{
    points = {
        { 0.0f, 0.0f }, { 0.25f, 1.0f }, { 0.5f, 0.0f }, { 0.75f, -1.0f }, { 1.0f, 0.0f }
    };

    setInterceptsMouseClicks (true, false);
    updateTable();
}

juce::Point<float> LfoShapeEditor::toScreen (ShapePoint p) const
{
    const auto bounds = getLocalBounds().toFloat();
    const float x = p.x * bounds.getWidth();
    const float y = bounds.getHeight() * 0.5f - p.y * (bounds.getHeight() * 0.5f - 4.0f);
    return { x, y };
}

LfoShapeEditor::ShapePoint LfoShapeEditor::toShapePoint (juce::Point<float> screenPos) const
{
    const auto bounds = getLocalBounds().toFloat();
    const float x = juce::jlimit (0.0f, 1.0f, screenPos.x / bounds.getWidth());
    const float halfHeight = bounds.getHeight() * 0.5f - 4.0f;
    const float y = juce::jlimit (-1.0f, 1.0f, (bounds.getHeight() * 0.5f - screenPos.y) / halfHeight);
    return { x, y };
}

int LfoShapeEditor::findNearestPointIndex (juce::Point<float> screenPos) const
{
    for (int i = 0; i < (int) points.size(); ++i)
        if (toScreen (points[(size_t) i]).getDistanceFrom (screenPos) <= hitRadiusPixels)
            return i;

    return -1;
}

void LfoShapeEditor::sortPoints()
{
    std::sort (points.begin(), points.end(), [] (const ShapePoint& a, const ShapePoint& b) { return a.x < b.x; });
}

void LfoShapeEditor::updateTable()
{
    if (table == nullptr)
        return;

    for (int i = 0; i < tableSize; ++i)
    {
        const float x = static_cast<float> (i) / static_cast<float> (tableSize - 1);

        size_t segment = 0;
        while (segment + 1 < points.size() - 1 && x > points[segment + 1].x)
            ++segment;

        const auto& a = points[segment];
        const auto& b = points[segment + 1];
        const float t = (b.x > a.x) ? (x - a.x) / (b.x - a.x) : 0.0f;
        const float y = a.y + (b.y - a.y) * juce::jlimit (0.0f, 1.0f, t);

        table[i].store (y, std::memory_order_relaxed);
    }
}

void LfoShapeEditor::mouseDown (const juce::MouseEvent& event)
{
    if (onDraw)
        onDraw();

    const auto pos = event.position;
    const int hit = findNearestPointIndex (pos);

    if (hit >= 0)
    {
        draggingIndex = hit;
        return;
    }

    points.push_back (toShapePoint (pos));
    sortPoints();
    draggingIndex = findNearestPointIndex (pos);

    updateTable();
    repaint();
}

void LfoShapeEditor::mouseDrag (const juce::MouseEvent& event)
{
    if (draggingIndex < 0)
        return;

    auto newPoint = toShapePoint (event.position);

    const bool isFirst = draggingIndex == 0;
    const bool isLast  = draggingIndex == (int) points.size() - 1;

    if (isFirst)      newPoint.x = 0.0f;
    else if (isLast)  newPoint.x = 1.0f;

    points[(size_t) draggingIndex] = newPoint;

    if (! isFirst && ! isLast)
        sortPoints();

    updateTable();
    repaint();
}

void LfoShapeEditor::mouseDoubleClick (const juce::MouseEvent& event)
{
    const int hit = findNearestPointIndex (event.position);

    if (hit > 0 && hit < (int) points.size() - 1)
    {
        points.erase (points.begin() + hit);
        updateTable();
        repaint();
    }
}

void LfoShapeEditor::paint (juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();

    g.setColour (juce::Colours::black.withAlpha (0.3f));
    g.fillRect (bounds);

    g.setColour (juce::Colours::white.withAlpha (0.15f));
    g.drawHorizontalLine (static_cast<int> (bounds.getHeight() * 0.5f), 0.0f, bounds.getWidth());

    if (points.size() >= 2)
    {
        juce::Path path;
        path.startNewSubPath (toScreen (points.front()));
        for (size_t i = 1; i < points.size(); ++i)
            path.lineTo (toScreen (points[i]));

        g.setColour (juce::Colours::orange);
        g.strokePath (path, juce::PathStrokeType (1.5f));
    }

    g.setColour (juce::Colours::orange);
    for (const auto& p : points)
        g.fillEllipse (juce::Rectangle<float> (6.0f, 6.0f).withCentre (toScreen (p)));

    g.setColour (juce::Colours::white.withAlpha (0.4f));
    g.drawRect (bounds, 1.0f);
}

void LfoShapeEditor::resized()
{
    updateTable();
}
