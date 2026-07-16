#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include "PluginProcessor.h"
#include "LfoShapeEditor.h"
#include "EnvelopeEditor.h"
#include "ModulatableSlider.h"
#include "OpenwaveLookAndFeel.h"
#include "LfoDragHandle.h"
#include "WaveformPreview.h"
#include "PresetManager.h"
#include "FxSlotComponent.h"
#include <array>

class OpenwaveAudioProcessorEditor : public juce::AudioProcessorEditor,
                                        public juce::DragAndDropContainer
{
public:
    explicit OpenwaveAudioProcessorEditor (OpenwaveAudioProcessor&);
    ~OpenwaveAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    using ComboBoxAttachment = juce::AudioProcessorValueTreeState::ComboBoxAttachment;
    using SliderAttachment   = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ButtonAttachment   = juce::AudioProcessorValueTreeState::ButtonAttachment;

    // Every control lives inside this fixed-resolution (referenceWidth x referenceHeight)
    // component instead of directly on the editor, so the whole UI can be scaled as one
    // unit via setTransform() when the host/user resizes the actual window - the layout
    // logic itself (layoutContent()) never has to know the real window size.
    struct ContentPanel : public juce::Component
    {
        std::function<void (juce::Graphics&)> onPaint;
        void paint (juce::Graphics& g) override { if (onPaint) onPaint (g); }
    };

    static constexpr int referenceWidth  = 920;
    static constexpr int referenceHeight = 1170;
    static constexpr int navBarHeight    = 34;
    static constexpr int presetBarHeight = 30;
    static constexpr int keyboardAreaHeight = 100;

    ContentPanel content;
    void layoutContent();
    void paintContent (juce::Graphics&);

    struct OscillatorControls
    {
        juce::Label label;
        juce::ToggleButton enabledButton;
        juce::ComboBox waveformBox;
        std::unique_ptr<LfoShapeEditor> waveShapeEditor;
        std::unique_ptr<WaveformPreview> waveformPreview;
        juce::TextButton loadWavetableButton;
        std::unique_ptr<ModulatableSlider> wtPosSlider;
        juce::Label wtPosLabel;
        std::unique_ptr<juce::FileChooser> wavetableFileChooser;

        std::unique_ptr<ModulatableSlider> volumeSlider;
        juce::Label volumeLabel;
        std::unique_ptr<ModulatableSlider> panSlider;
        juce::Label panLabel;
        juce::Slider octaveSlider;
        juce::Label octaveLabel;
        std::unique_ptr<ModulatableSlider> fineTuneSlider;
        juce::Label fineTuneLabel;

        juce::Label unisonLabel;
        juce::Slider unisonVoicesSlider;
        juce::Label unisonVoicesLabel;
        std::unique_ptr<ModulatableSlider> unisonDetuneSlider;
        juce::Label unisonDetuneLabel;
        std::unique_ptr<ModulatableSlider> unisonSpreadSlider;
        juce::Label unisonSpreadLabel;
        juce::Slider phaseSlider;
        juce::Label phaseLabel;
        juce::Slider phaseRandSlider;
        juce::Label phaseRandLabel;

        juce::Label envLabel;
        std::unique_ptr<EnvelopeEditor> envelopeEditor;
        juce::Slider attackSlider, decaySlider, sustainSlider, releaseSlider;
        juce::Label attackLabel, decayLabel, sustainLabel, releaseLabel;

        juce::Label lfoLabel;
        std::unique_ptr<LfoDragHandle> lfoDragHandle;
        juce::ToggleButton lfoEnabledButton;
        juce::ComboBox lfoWaveformBox;
        juce::ToggleButton lfoSyncButton;
        juce::ComboBox lfoSyncDivisionBox;
        std::unique_ptr<ModulatableSlider> lfoRateSlider;
        juce::Label lfoRateLabel;
        std::unique_ptr<ModulatableSlider> lfoDepthSlider;
        juce::Label lfoDepthLabel;
        std::unique_ptr<LfoShapeEditor> lfoShapeEditor;

        std::unique_ptr<ButtonAttachment>   enabledAttachment;
        std::unique_ptr<ComboBoxAttachment> waveformAttachment;
        std::unique_ptr<SliderAttachment>   volumeAttachment;
        std::unique_ptr<SliderAttachment>   panAttachment;
        std::unique_ptr<SliderAttachment>   octaveAttachment;
        std::unique_ptr<SliderAttachment>   fineTuneAttachment;
        std::unique_ptr<SliderAttachment>   wtPosAttachment;
        std::unique_ptr<SliderAttachment>   unisonVoicesAttachment;
        std::unique_ptr<SliderAttachment>   unisonDetuneAttachment;
        std::unique_ptr<SliderAttachment>   unisonSpreadAttachment;
        std::unique_ptr<SliderAttachment>   phaseAttachment;
        std::unique_ptr<SliderAttachment>   phaseRandAttachment;
        std::unique_ptr<SliderAttachment>   attackAttachment, decayAttachment, sustainAttachment, releaseAttachment;
        std::unique_ptr<ButtonAttachment>   lfoEnabledAttachment;
        std::unique_ptr<ComboBoxAttachment> lfoWaveformAttachment;
        std::unique_ptr<ButtonAttachment>   lfoSyncEnabledAttachment;
        std::unique_ptr<ComboBoxAttachment> lfoSyncDivisionAttachment;
        std::unique_ptr<SliderAttachment>   lfoRateAttachment;
        std::unique_ptr<SliderAttachment>   lfoDepthAttachment;

        void setup (juce::Component& parent, OpenwaveAudioProcessor& proc, int oscIndex,
                    const juce::String& displayName);
        void layout (juce::Rectangle<int> area);
        void updateLfoSyncVisibility();
        void updateWaveformPreviewVisibility();
    };

    OpenwaveLookAndFeel lookAndFeel;
    juce::TooltipWindow tooltipWindow;

    OpenwaveAudioProcessor& processorRef;
    juce::MidiKeyboardComponent midiKeyboard;

    PresetManager presetManager;
    juce::ComboBox presetBox;
    juce::TextButton presetPrevButton { "<" };
    juce::TextButton presetNextButton { ">" };
    juce::TextButton presetSaveButton { "Save" };
    juce::TextButton presetInitButton { "Init" };

    // Top-left tab bar. OSC shows the main oscillator view; FX slides the rack drawer up
    // over it. Space is left for more tabs (e.g. a future matrix/arp page) to the right.
    juce::TextButton oscTabButton { "OSC" };
    juce::TextButton fxTabButton { "FX" };

    void refreshPresetList();
    void loadPresetIntoUi (const juce::String& name);
    void savePresetFromUi();

    // A rack-style drawer that slides up from behind the keyboard when the FX tab is
    // clicked, covering almost the whole window (like Serum's FX tab) - the nav bar,
    // preset bar, and keyboard strip stay visible/usable above and below it. Knobs are a
    // placeholder; this is meant to eventually get a real rack-hardware skin.
    ContentPanel fxRackPanel;
    bool fxRackVisible = false;
    juce::Rectangle<int> fxRackShownBounds;
    void setFxRackVisible (bool shouldBeVisible);

    std::array<OscillatorControls, 2> oscControls;
    std::array<juce::Rectangle<int>, 2> oscPanelBounds;

    juce::Label filterLabel;
    juce::ComboBox filterTypeBox;
    std::unique_ptr<ModulatableSlider> filterCutoffSlider, filterResonanceSlider;
    juce::Label filterCutoffLabel, filterResonanceLabel;
    std::unique_ptr<ComboBoxAttachment> filterTypeAttachment;
    std::unique_ptr<SliderAttachment> filterCutoffAttachment, filterResonanceAttachment;

    std::array<std::unique_ptr<FxSlotComponent>, numFxSlots> fxSlotComponents;

    juce::Label voiceLabel;
    juce::ComboBox voiceModeBox;
    juce::Slider glideTimeSlider;
    juce::Label glideTimeLabel;
    std::unique_ptr<ComboBoxAttachment> voiceModeAttachment;
    std::unique_ptr<SliderAttachment> glideTimeAttachment;

    std::array<juce::Rectangle<int>, 2> bottomPanelBounds; // Voice, Filter - each drawn as its own grouped box

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (OpenwaveAudioProcessorEditor)
};
