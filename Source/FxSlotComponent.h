#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"

// One rack-style FX slot: empty (dashed placeholder, double-click to add) or holding one
// of the RackEffectType effects, showing that effect's own knobs plus a bypass toggle and
// a remove button. A stand-in for what will eventually be a real analog-rack-hardware
// skin - the knob layout/behaviour underneath won't need to change when that skin lands.
class FxSlotComponent : public juce::Component,
                         public juce::SettableTooltipClient
{
public:
    FxSlotComponent (OpenwaveAudioProcessor& processorToUse, int slotIndexIn);

    void paint (juce::Graphics&) override;
    void resized() override;
    void mouseDoubleClick (const juce::MouseEvent&) override;

private:
    using SliderAttachment   = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ButtonAttachment   = juce::AudioProcessorValueTreeState::ButtonAttachment;
    using ComboBoxAttachment = juce::AudioProcessorValueTreeState::ComboBoxAttachment;

    RackEffectType currentType() const;
    void showTypeMenu();
    void setEffectType (RackEffectType newType);
    void rebuildForCurrentType();
    void updateDelaySyncVisibility();

    OpenwaveAudioProcessor& processor;
    int slotIndex;
    juce::String slotPrefix;

    juce::Label typeLabel;
    juce::ToggleButton enabledButton { "On" };
    juce::TextButton removeButton { "x" };
    std::unique_ptr<ButtonAttachment> enabledAttachment;

    juce::OwnedArray<juce::Slider> knobs;
    juce::OwnedArray<juce::Label> knobLabels;
    juce::OwnedArray<SliderAttachment> knobAttachments;

    // Delay-only: replaces the free-running Time knob with a tempo-synced division when
    // enabled, the same pattern the LFOs use.
    juce::ToggleButton delaySyncButton { "Sync" };
    juce::ComboBox delaySyncDivisionBox;
    std::unique_ptr<ButtonAttachment> delaySyncAttachment;
    std::unique_ptr<ComboBoxAttachment> delaySyncDivisionAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (FxSlotComponent)
};
