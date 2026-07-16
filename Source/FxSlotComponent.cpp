#include "FxSlotComponent.h"

namespace
{
    struct KnobDef { juce::String paramSuffix; juce::String label; int decimals; juce::String unitSuffix; };

    std::vector<KnobDef> getKnobDefs (RackEffectType type)
    {
        switch (type)
        {
            case RackEffectType::Distortion:
                return { { "DistDrive", "Drive", 1, "" }, { "DistMix", "Mix", 2, "" } };
            case RackEffectType::Reverb:
                return { { "ReverbSize", "Size", 2, "" }, { "ReverbDamping", "Damping", 2, "" },
                          { "ReverbWidth", "Width", 2, "" }, { "ReverbMix", "Mix", 2, "" } };
            case RackEffectType::EQ:
                return { { "EqLowFreq", "Lo Freq", 0, " Hz" }, { "EqLowGain", "Lo Gain", 1, " dB" }, { "EqLowQ", "Lo Q", 2, "" },
                          { "EqMidFreq", "Mid Freq", 0, " Hz" }, { "EqMidGain", "Mid Gain", 1, " dB" }, { "EqMidQ", "Mid Q", 2, "" },
                          { "EqHighFreq", "Hi Freq", 0, " Hz" }, { "EqHighGain", "Hi Gain", 1, " dB" }, { "EqHighQ", "Hi Q", 2, "" } };
            case RackEffectType::Chorus:
                return { { "ChorusRate", "Rate", 2, " Hz" }, { "ChorusDepth", "Depth", 2, "" }, { "ChorusMix", "Mix", 2, "" } };
            case RackEffectType::Delay:
                return { { "DelayTime", "Time", 2, " s" }, { "DelayFeedback", "Feedback", 2, "" }, { "DelayMix", "Mix", 2, "" } };
            default:
                return {};
        }
    }

    juce::String getEffectName (RackEffectType type)
    {
        switch (type)
        {
            case RackEffectType::Distortion: return "Distortion";
            case RackEffectType::Reverb:     return "Reverb";
            case RackEffectType::EQ:         return "EQ";
            case RackEffectType::Chorus:     return "Chorus";
            case RackEffectType::Delay:      return "Delay";
            default: return "Empty";
        }
    }
}

FxSlotComponent::FxSlotComponent (OpenwaveAudioProcessor& processorToUse, int slotIndexIn)
    : processor (processorToUse), slotIndex (slotIndexIn),
      slotPrefix ("fxSlot" + juce::String (slotIndexIn))
{
    typeLabel.setJustificationType (juce::Justification::centredLeft);
    typeLabel.setFont (juce::Font (juce::FontOptions (15.0f, juce::Font::bold)));
    addAndMakeVisible (typeLabel);

    enabledButton.setTooltip ("Bypass this slot without removing it.");
    addAndMakeVisible (enabledButton);

    removeButton.setTooltip ("Remove this effect.");
    removeButton.onClick = [this] { setEffectType (RackEffectType::None); };
    addAndMakeVisible (removeButton);

    delaySyncButton.setTooltip ("Sync delay time to the host tempo instead of a free-running seconds value.");
    delaySyncButton.onClick = [this] { updateDelaySyncVisibility(); resized(); };
    addAndMakeVisible (delaySyncButton);

    delaySyncDivisionBox.addItemList ({ "1/16 T", "1/16", "1/16 D", "1/8 T", "1/8", "1/8 D",
                                         "1/4 T", "1/4", "1/4 D", "1/2", "1/1", "2/1" }, 1);
    addAndMakeVisible (delaySyncDivisionBox);

    setInterceptsMouseClicks (true, false);
    rebuildForCurrentType();
}

RackEffectType FxSlotComponent::currentType() const
{
    return static_cast<RackEffectType> (static_cast<int> (
        processor.apvts.getRawParameterValue (slotPrefix + "Type")->load()));
}

void FxSlotComponent::mouseDoubleClick (const juce::MouseEvent&)
{
    showTypeMenu();
}

void FxSlotComponent::showTypeMenu()
{
    juce::PopupMenu menu;
    menu.addItem (1, "Empty (remove effect)");
    menu.addSeparator();
    menu.addItem (2, "Distortion");
    menu.addItem (3, "Reverb");
    menu.addItem (4, "EQ");
    menu.addItem (5, "Chorus");
    menu.addItem (6, "Delay");

    menu.showMenuAsync (juce::PopupMenu::Options().withParentComponent (this),
        [this] (int result)
        {
            if (result <= 0)
                return;
            setEffectType (static_cast<RackEffectType> (result - 1));
        });
}

void FxSlotComponent::setEffectType (RackEffectType newType)
{
    if (auto* param = processor.apvts.getParameter (slotPrefix + "Type"))
    {
        param->beginChangeGesture();
        param->setValueNotifyingHost (param->convertTo0to1 (static_cast<float> (newType)));
        param->endChangeGesture();
    }

    rebuildForCurrentType();
}

void FxSlotComponent::rebuildForCurrentType()
{
    const auto type = currentType();
    const bool isEmpty = type == RackEffectType::None;

    typeLabel.setVisible (! isEmpty);
    typeLabel.setText (getEffectName (type), juce::dontSendNotification);
    enabledButton.setVisible (! isEmpty);
    removeButton.setVisible (! isEmpty);

    enabledAttachment.reset();
    if (! isEmpty)
        enabledAttachment = std::make_unique<ButtonAttachment> (processor.apvts, slotPrefix + "Enabled", enabledButton);

    knobAttachments.clear();
    knobs.clear();
    knobLabels.clear();

    for (const auto& def : getKnobDefs (type))
    {
        auto* knob = knobs.add (new juce::Slider());
        knob->setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        knob->setTextBoxStyle (juce::Slider::TextBoxBelow, false, 50, 16);
        addAndMakeVisible (knob);

        auto* label = knobLabels.add (new juce::Label());
        label->setJustificationType (juce::Justification::centred);
        label->setText (def.label, juce::dontSendNotification);
        addAndMakeVisible (label);

        knobAttachments.add (new SliderAttachment (processor.apvts, slotPrefix + def.paramSuffix, *knob));

        const int decimals = def.decimals;
        const juce::String suffix = def.unitSuffix;
        knob->textFromValueFunction = [decimals, suffix] (double v) { return juce::String (v, decimals) + suffix; };
        knob->updateText();
    }

    const bool isDelay = type == RackEffectType::Delay;
    delaySyncAttachment.reset();
    delaySyncButton.setVisible (isDelay);
    if (isDelay)
        delaySyncAttachment = std::make_unique<ButtonAttachment> (processor.apvts, slotPrefix + "DelaySyncEnabled", delaySyncButton);

    updateDelaySyncVisibility();

    resized();
    repaint();
}

void FxSlotComponent::updateDelaySyncVisibility()
{
    const bool isDelay = currentType() == RackEffectType::Delay;
    const bool synced = isDelay && delaySyncButton.getToggleState();

    delaySyncDivisionAttachment.reset();
    delaySyncDivisionBox.setVisible (synced);
    if (synced)
        delaySyncDivisionAttachment = std::make_unique<ComboBoxAttachment> (processor.apvts, slotPrefix + "DelaySyncDivision", delaySyncDivisionBox);

    // Time is always knobs[0] for the Delay knob set (see getKnobDefs) - hide it while
    // synced, since the division combo takes over that same slot.
    if (isDelay && ! knobs.isEmpty())
        knobs[0]->setVisible (! synced);
    if (isDelay && ! knobLabels.isEmpty())
        knobLabels[0]->setVisible (! synced);
}

void FxSlotComponent::resized()
{
    auto area = getLocalBounds().reduced (8, 6);

    auto headerRow = area.removeFromTop (18);
    typeLabel.setBounds (headerRow.removeFromLeft (80));
    removeButton.setBounds (headerRow.removeFromRight (20));
    headerRow.removeFromRight (4);
    enabledButton.setBounds (headerRow.removeFromRight (36));
    headerRow.removeFromRight (8);
    if (delaySyncButton.isVisible())
        delaySyncButton.setBounds (headerRow.removeFromRight (50));

    area.removeFromTop (4);

    if (knobs.isEmpty())
        return;

    const int count = knobs.size();
    const int knobWidth = area.getWidth() / count;
    for (int i = 0; i < count; ++i)
    {
        auto knobArea = (i == count - 1) ? area : area.removeFromLeft (knobWidth);

        if (i == 0 && delaySyncDivisionBox.isVisible())
        {
            delaySyncDivisionBox.setBounds (knobArea.reduced (4, 0).withSizeKeepingCentre (knobArea.getWidth() - 8, 26));
            continue;
        }

        auto labelArea = knobArea.removeFromBottom (14);
        knobs[i]->setBounds (knobArea);
        knobLabels[i]->setBounds (labelArea);
    }
}

void FxSlotComponent::paint (juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat().reduced (2.0f);
    const bool empty = currentType() == RackEffectType::None;

    g.setColour (juce::Colour (0xff141418));
    g.fillRoundedRectangle (bounds, 5.0f);

    g.setColour (empty ? juce::Colours::white.withAlpha (0.15f) : juce::Colour (0xffff8c3c).withAlpha (0.5f));
    g.drawRoundedRectangle (bounds, 5.0f, empty ? 1.0f : 1.5f);

    if (empty)
    {
        g.setColour (juce::Colours::white.withAlpha (0.35f));
        g.setFont (juce::FontOptions (13.0f));
        g.drawText ("Double-click to add an effect", bounds, juce::Justification::centred);
    }
}
