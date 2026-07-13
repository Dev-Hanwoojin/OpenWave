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

    struct OscillatorControls
    {
        juce::Label label;
        juce::ToggleButton enabledButton;
        juce::ComboBox waveformBox;
        std::unique_ptr<LfoShapeEditor> waveShapeEditor;
        std::unique_ptr<WaveformPreview> waveformPreview;
        juce::TextButton loadWavetableButton;
        juce::Slider wtPosSlider;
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
        juce::Slider unisonDetuneSlider;
        juce::Label unisonDetuneLabel;
        juce::Slider unisonSpreadSlider;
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
        juce::Slider lfoRateSlider;
        juce::Label lfoRateLabel;
        juce::Slider lfoDepthSlider;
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

    void refreshPresetList();
    void loadPresetIntoUi (const juce::String& name);
    void savePresetFromUi();

    std::array<OscillatorControls, 2> oscControls;
    std::array<juce::Rectangle<int>, 2> oscPanelBounds;

    juce::Label filterLabel;
    juce::ComboBox filterTypeBox;
    juce::Slider filterCutoffSlider, filterResonanceSlider;
    juce::Label filterCutoffLabel, filterResonanceLabel;
    std::unique_ptr<ComboBoxAttachment> filterTypeAttachment;
    std::unique_ptr<SliderAttachment> filterCutoffAttachment, filterResonanceAttachment;

    juce::Label fxLabel;
    juce::Slider distortionDriveSlider, distortionMixSlider, reverbSizeSlider, reverbMixSlider;
    juce::Label distortionDriveLabel, distortionMixLabel, reverbSizeLabel, reverbMixLabel;
    std::unique_ptr<SliderAttachment> distortionDriveAttachment, distortionMixAttachment,
                                       reverbSizeAttachment, reverbMixAttachment;

    juce::Label voiceLabel;
    juce::ComboBox voiceModeBox;
    juce::Slider glideTimeSlider;
    juce::Label glideTimeLabel;
    std::unique_ptr<ComboBoxAttachment> voiceModeAttachment;
    std::unique_ptr<SliderAttachment> glideTimeAttachment;

    std::array<juce::Rectangle<int>, 3> bottomPanelBounds; // Voice, Filter, FX - each drawn as its own grouped box

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (OpenwaveAudioProcessorEditor)
};
