#include "PluginEditor.h"

namespace
{
    // AudioProcessorValueTreeState::SliderAttachment always overwrites
    // slider.textFromValueFunction with its own parameter-text formatter, so
    // Slider::setNumDecimalPlacesToDisplay() alone has no effect on an attached
    // slider. Call this AFTER creating the attachment to force a short, fixed-precision
    // display instead.
    void applyDecimalFormat (juce::Slider& slider, int decimalPlaces, const juce::String& suffix = {})
    {
        slider.textFromValueFunction = [decimalPlaces, suffix] (double v)
        {
            return juce::String (v, decimalPlaces) + suffix;
        };
        slider.updateText();
    }
}

void OpenwaveAudioProcessorEditor::OscillatorControls::setup (
    juce::Component& parent, OpenwaveAudioProcessor& proc, int oscIndex,
    const juce::String& displayName)
{
    auto& apvts = proc.apvts;
    const juce::String oscId = "osc" + juce::String (oscIndex + 1);
    const int targetBase = oscIndex * OpenwaveAudioProcessor::numModTargetsPerOsc;

    label.setText (displayName, juce::dontSendNotification);
    label.setJustificationType (juce::Justification::centred);
    parent.addAndMakeVisible (label);

    enabledButton.setButtonText ("On");
    parent.addAndMakeVisible (enabledButton);
    enabledAttachment = std::make_unique<ButtonAttachment> (apvts, oscId + "Enabled", enabledButton);

    waveformBox.addItemList ({ "Basic Shapes", "Custom", "Wavetable" }, 1);
    parent.addAndMakeVisible (waveformBox);
    waveformAttachment = std::make_unique<ComboBoxAttachment> (apvts, oscId + "Waveform", waveformBox);
    waveformBox.onChange = [this] { updateWaveformPreviewVisibility(); };

    waveShapeEditor = std::make_unique<LfoShapeEditor> (proc.getCustomOscTable (oscIndex), customShapeTableSize);
    waveShapeEditor->setTooltip ("Click/drag to draw a custom waveform.");
    waveShapeEditor->onDraw = [this]
    {
        waveformBox.setSelectedItemIndex (static_cast<int> (OscWaveform::Custom), juce::sendNotification);
    };
    parent.addAndMakeVisible (*waveShapeEditor);

    waveformPreview = std::make_unique<WaveformPreview> (
        [&proc, oscIndex] (double t) { return proc.previewOscWaveform (oscIndex, t); });
    waveformPreview->setTooltip ("Live preview of the current Basic Shapes/Wavetable frame at WT Pos. Select \"Custom\" above to draw your own instead.");
    parent.addAndMakeVisible (*waveformPreview);

    updateWaveformPreviewVisibility();

    loadWavetableButton.setButtonText ("Load WT...");
    loadWavetableButton.setTooltip ("Load a .wav wavetable file (single-cycle frames of 2048 samples each). Select \"Wavetable\" above to use it.");
    parent.addAndMakeVisible (loadWavetableButton);
    loadWavetableButton.onClick = [this, &proc, oscIndex]
    {
        wavetableFileChooser = std::make_unique<juce::FileChooser> ("Load Wavetable (.wav)", juce::File(), "*.wav");
        wavetableFileChooser->launchAsync (
            juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
            [&proc, oscIndex] (const juce::FileChooser& fc)
            {
                auto file = fc.getResult();
                if (file.existsAsFile())
                    proc.loadWavetableFromFile (oscIndex, file);
            });
    };

    wtPosSlider = std::make_unique<ModulatableSlider> (proc, targetBase + OpenwaveAudioProcessor::Osc1WtPos);
    wtPosSlider->setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    wtPosSlider->setTextBoxStyle (juce::Slider::TextBoxBelow, false, 60, 20);
    wtPosSlider->setTooltip ("Right-click to link an LFO to WT Pos.");
    parent.addAndMakeVisible (*wtPosSlider);
    wtPosLabel.setText ("WT Pos", juce::dontSendNotification);
    wtPosLabel.setJustificationType (juce::Justification::centred);
    parent.addAndMakeVisible (wtPosLabel);
    wtPosAttachment = std::make_unique<SliderAttachment> (apvts, oscId + "WtPos", *wtPosSlider);
    applyDecimalFormat (*wtPosSlider, 2);

    volumeSlider = std::make_unique<ModulatableSlider> (proc, targetBase + OpenwaveAudioProcessor::Osc1Volume);
    volumeSlider->setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    volumeSlider->setTextBoxStyle (juce::Slider::TextBoxBelow, false, 60, 20);
    volumeSlider->setTooltip ("Right-click to link an LFO to Volume.");
    parent.addAndMakeVisible (*volumeSlider);
    volumeLabel.setText ("Volume", juce::dontSendNotification);
    volumeLabel.setJustificationType (juce::Justification::centred);
    parent.addAndMakeVisible (volumeLabel);
    volumeAttachment = std::make_unique<SliderAttachment> (apvts, oscId + "Volume", *volumeSlider);
    applyDecimalFormat (*volumeSlider, 2);

    panSlider = std::make_unique<ModulatableSlider> (proc, targetBase + OpenwaveAudioProcessor::Osc1Pan);
    panSlider->setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    panSlider->setTextBoxStyle (juce::Slider::TextBoxBelow, false, 60, 20);
    panSlider->setTooltip ("Right-click to link an LFO to Pan.");
    parent.addAndMakeVisible (*panSlider);
    panLabel.setText ("Pan", juce::dontSendNotification);
    panLabel.setJustificationType (juce::Justification::centred);
    parent.addAndMakeVisible (panLabel);
    panAttachment = std::make_unique<SliderAttachment> (apvts, oscId + "Pan", *panSlider);
    applyDecimalFormat (*panSlider, 2);

    octaveSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    octaveSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 60, 20);
    parent.addAndMakeVisible (octaveSlider);
    octaveLabel.setText ("Octave", juce::dontSendNotification);
    octaveLabel.setJustificationType (juce::Justification::centred);
    parent.addAndMakeVisible (octaveLabel);
    octaveAttachment = std::make_unique<SliderAttachment> (apvts, oscId + "Octave", octaveSlider);
    applyDecimalFormat (octaveSlider, 0);

    fineTuneSlider = std::make_unique<ModulatableSlider> (proc, targetBase + OpenwaveAudioProcessor::Osc1FineTune);
    fineTuneSlider->setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    fineTuneSlider->setTextBoxStyle (juce::Slider::TextBoxBelow, false, 60, 20);
    fineTuneSlider->setTooltip ("Right-click to link an LFO to Fine Tune (vibrato).");
    parent.addAndMakeVisible (*fineTuneSlider);
    fineTuneLabel.setText ("Fine Tune", juce::dontSendNotification);
    fineTuneLabel.setJustificationType (juce::Justification::centred);
    parent.addAndMakeVisible (fineTuneLabel);
    fineTuneAttachment = std::make_unique<SliderAttachment> (apvts, oscId + "FineTune", *fineTuneSlider);
    applyDecimalFormat (*fineTuneSlider, 1, " ct");

    unisonLabel.setText ("Unison / Phase", juce::dontSendNotification);
    unisonLabel.setJustificationType (juce::Justification::centred);
    parent.addAndMakeVisible (unisonLabel);

    unisonVoicesSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    unisonVoicesSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 60, 20);
    parent.addAndMakeVisible (unisonVoicesSlider);
    unisonVoicesLabel.setText ("Voices", juce::dontSendNotification);
    unisonVoicesLabel.setJustificationType (juce::Justification::centred);
    parent.addAndMakeVisible (unisonVoicesLabel);
    unisonVoicesAttachment = std::make_unique<SliderAttachment> (apvts, oscId + "UnisonVoices", unisonVoicesSlider);
    applyDecimalFormat (unisonVoicesSlider, 0);

    unisonDetuneSlider = std::make_unique<ModulatableSlider> (proc, targetBase + OpenwaveAudioProcessor::Osc1UnisonDetune);
    unisonDetuneSlider->setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    unisonDetuneSlider->setTextBoxStyle (juce::Slider::TextBoxBelow, false, 60, 20);
    unisonDetuneSlider->setTooltip ("Right-click to link an LFO to Unison Detune.");
    parent.addAndMakeVisible (*unisonDetuneSlider);
    unisonDetuneLabel.setText ("Detune", juce::dontSendNotification);
    unisonDetuneLabel.setJustificationType (juce::Justification::centred);
    parent.addAndMakeVisible (unisonDetuneLabel);
    unisonDetuneAttachment = std::make_unique<SliderAttachment> (apvts, oscId + "UnisonDetune", *unisonDetuneSlider);
    applyDecimalFormat (*unisonDetuneSlider, 2);

    unisonSpreadSlider = std::make_unique<ModulatableSlider> (proc, targetBase + OpenwaveAudioProcessor::Osc1UnisonSpread);
    unisonSpreadSlider->setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    unisonSpreadSlider->setTextBoxStyle (juce::Slider::TextBoxBelow, false, 60, 20);
    unisonSpreadSlider->setTooltip ("Right-click to link an LFO to Unison Spread.");
    parent.addAndMakeVisible (*unisonSpreadSlider);
    unisonSpreadLabel.setText ("Spread", juce::dontSendNotification);
    unisonSpreadLabel.setJustificationType (juce::Justification::centred);
    parent.addAndMakeVisible (unisonSpreadLabel);
    unisonSpreadAttachment = std::make_unique<SliderAttachment> (apvts, oscId + "UnisonSpread", *unisonSpreadSlider);
    applyDecimalFormat (*unisonSpreadSlider, 2);

    phaseSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    phaseSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 60, 20);
    phaseSlider.setTooltip ("Waveform start position on every note-on.");
    parent.addAndMakeVisible (phaseSlider);
    phaseLabel.setText ("Phase", juce::dontSendNotification);
    phaseLabel.setJustificationType (juce::Justification::centred);
    parent.addAndMakeVisible (phaseLabel);
    phaseAttachment = std::make_unique<SliderAttachment> (apvts, oscId + "Phase", phaseSlider);
    applyDecimalFormat (phaseSlider, 0, " deg");

    phaseRandSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    phaseRandSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 60, 20);
    phaseRandSlider.setTooltip ("0 = always start at Phase exactly (punchy/plucky). 1 = fully random start per note (rich/natural).");
    parent.addAndMakeVisible (phaseRandSlider);
    phaseRandLabel.setText ("Rand", juce::dontSendNotification);
    phaseRandLabel.setJustificationType (juce::Justification::centred);
    parent.addAndMakeVisible (phaseRandLabel);
    phaseRandAttachment = std::make_unique<SliderAttachment> (apvts, oscId + "PhaseRand", phaseRandSlider);
    applyDecimalFormat (phaseRandSlider, 2);

    envLabel.setText ("AMP ENV", juce::dontSendNotification);
    envLabel.setJustificationType (juce::Justification::centred);
    parent.addAndMakeVisible (envLabel);

    envelopeEditor = std::make_unique<EnvelopeEditor> (apvts, oscId + "Attack", oscId + "Decay",
                                                        oscId + "Sustain", oscId + "Release",
                                                        oscId + "AttackCurve", oscId + "DecayCurve", oscId + "ReleaseCurve");
    envelopeEditor->setTooltip ("Drag the dots to shape Attack, Decay/Sustain, and Release. Drag the small white handles to bend each curve.");
    parent.addAndMakeVisible (*envelopeEditor);

    {
        juce::Slider* sliders[] { &attackSlider, &decaySlider, &sustainSlider, &releaseSlider };
        juce::Label*  labels[]  { &attackLabel,  &decayLabel,  &sustainLabel,  &releaseLabel };
        const char* names[]     { "Attack", "Decay", "Sustain", "Release" };
        const char* paramIds[]  { "Attack", "Decay", "Sustain", "Release" };
        std::unique_ptr<SliderAttachment>* attachments[] { &attackAttachment, &decayAttachment, &sustainAttachment, &releaseAttachment };

        for (int i = 0; i < 4; ++i)
        {
            sliders[i]->setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
            sliders[i]->setTextBoxStyle (juce::Slider::TextBoxBelow, false, 60, 20);
            parent.addAndMakeVisible (*sliders[i]);
            labels[i]->setText (names[i], juce::dontSendNotification);
            labels[i]->setJustificationType (juce::Justification::centred);
            parent.addAndMakeVisible (*labels[i]);
            *attachments[i] = std::make_unique<SliderAttachment> (apvts, oscId + paramIds[i], *sliders[i]);
            applyDecimalFormat (*sliders[i], 2, i == 2 ? "" : " s"); // Sustain is a level (0..1), not a time
        }
    }

    lfoLabel.setText ("LFO", juce::dontSendNotification);
    lfoLabel.setJustificationType (juce::Justification::centred);
    parent.addAndMakeVisible (lfoLabel);

    lfoDragHandle = std::make_unique<LfoDragHandle> (oscIndex);
    parent.addAndMakeVisible (*lfoDragHandle);

    lfoEnabledButton.setButtonText ("On");
    parent.addAndMakeVisible (lfoEnabledButton);
    lfoEnabledAttachment = std::make_unique<ButtonAttachment> (apvts, oscId + "LfoEnabled", lfoEnabledButton);

    lfoWaveformBox.addItemList ({ "Sine", "Triangle", "Square", "Saw", "Sample & Hold", "Custom" }, 1);
    parent.addAndMakeVisible (lfoWaveformBox);
    lfoWaveformAttachment = std::make_unique<ComboBoxAttachment> (apvts, oscId + "LfoWaveform", lfoWaveformBox);

    lfoShapeEditor = std::make_unique<LfoShapeEditor> (proc.getCustomLfoTable (oscIndex), customShapeTableSize);
    lfoShapeEditor->setTooltip ("Click/drag to draw a custom LFO shape.");
    lfoShapeEditor->onDraw = [this]
    {
        lfoWaveformBox.setSelectedItemIndex (static_cast<int> (LfoWaveform::Custom), juce::sendNotification);
    };
    parent.addAndMakeVisible (*lfoShapeEditor);

    lfoSyncButton.setButtonText ("Sync");
    lfoSyncButton.setTooltip ("Switch the LFO between free Hz and host-tempo-synced note divisions.");
    parent.addAndMakeVisible (lfoSyncButton);
    lfoSyncEnabledAttachment = std::make_unique<ButtonAttachment> (apvts, oscId + "LfoSyncEnabled", lfoSyncButton);
    lfoSyncButton.onClick = [this] { updateLfoSyncVisibility(); };

    lfoSyncDivisionBox.addItemList ({ "1/16 T", "1/16", "1/16 D", "1/8 T", "1/8", "1/8 D",
                                       "1/4 T", "1/4", "1/4 D", "1/2", "1/1", "2/1" }, 1);
    parent.addAndMakeVisible (lfoSyncDivisionBox);
    lfoSyncDivisionAttachment = std::make_unique<ComboBoxAttachment> (apvts, oscId + "LfoSyncDivision", lfoSyncDivisionBox);

    const int lfoRateTarget  = (oscIndex == 0) ? OpenwaveAudioProcessor::Lfo1Rate  : OpenwaveAudioProcessor::Lfo2Rate;
    const int lfoDepthTarget = (oscIndex == 0) ? OpenwaveAudioProcessor::Lfo1Depth : OpenwaveAudioProcessor::Lfo2Depth;

    lfoRateSlider = std::make_unique<ModulatableSlider> (proc, lfoRateTarget);
    lfoRateSlider->setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    lfoRateSlider->setTextBoxStyle (juce::Slider::TextBoxBelow, false, 60, 20);
    lfoRateSlider->setTooltip ("Right-click to link the other LFO to Rate.");
    parent.addAndMakeVisible (*lfoRateSlider);
    lfoRateLabel.setText ("Rate", juce::dontSendNotification);
    lfoRateLabel.setJustificationType (juce::Justification::centred);
    parent.addAndMakeVisible (lfoRateLabel);
    lfoRateAttachment = std::make_unique<SliderAttachment> (apvts, oscId + "LfoRate", *lfoRateSlider);
    applyDecimalFormat (*lfoRateSlider, 2, " Hz");

    updateLfoSyncVisibility();

    lfoDepthSlider = std::make_unique<ModulatableSlider> (proc, lfoDepthTarget);
    lfoDepthSlider->setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    lfoDepthSlider->setTextBoxStyle (juce::Slider::TextBoxBelow, false, 60, 20);
    lfoDepthSlider->setTooltip ("Right-click to link the other LFO to Depth.");
    parent.addAndMakeVisible (*lfoDepthSlider);
    lfoDepthLabel.setText ("Depth", juce::dontSendNotification);
    lfoDepthLabel.setJustificationType (juce::Justification::centred);
    parent.addAndMakeVisible (lfoDepthLabel);
    lfoDepthAttachment = std::make_unique<SliderAttachment> (apvts, oscId + "LfoDepth", *lfoDepthSlider);
    applyDecimalFormat (*lfoDepthSlider, 2);
}

void OpenwaveAudioProcessorEditor::OscillatorControls::updateLfoSyncVisibility()
{
    const bool synced = lfoSyncButton.getToggleState();
    lfoSyncDivisionBox.setVisible (synced);
    if (lfoRateSlider != nullptr) lfoRateSlider->setVisible (! synced);
    lfoRateLabel.setVisible (! synced);
}

void OpenwaveAudioProcessorEditor::OscillatorControls::updateWaveformPreviewVisibility()
{
    const bool isCustom = waveformBox.getSelectedItemIndex() == 1; // "Basic Shapes", Custom, Wavetable
    if (waveShapeEditor != nullptr)  waveShapeEditor->setVisible (isCustom);
    if (waveformPreview != nullptr)  waveformPreview->setVisible (! isCustom);
}

namespace
{
    // Lays out `count` equal-width knob+label pairs across `row`, calling setKnob(i, knobArea)
    // for each. Used to keep knob rows proportional to whatever column width is available,
    // since OSC panels are now narrower (side-by-side) than before.
    template <typename SetKnobFn>
    void layoutKnobRow (juce::Rectangle<int> row, int count, SetKnobFn&& setKnob)
    {
        const int knobWidth = row.getWidth() / count;
        for (int i = 0; i < count; ++i)
        {
            auto knobArea = (i == count - 1) ? row : row.removeFromLeft (knobWidth);
            setKnob (i, knobArea);
        }
    }
}

void OpenwaveAudioProcessorEditor::OscillatorControls::layout (juce::Rectangle<int> area)
{
    auto headerRow = area.removeFromTop (26);
    enabledButton.setBounds (headerRow.removeFromRight (44).reduced (2, 3));
    waveformBox.setBounds (headerRow.removeFromRight (110).reduced (2, 3));
    loadWavetableButton.setBounds (headerRow.removeFromRight (80).reduced (2, 3));
    label.setBounds (headerRow);

    {
        auto waveArea = area.removeFromTop (90).reduced (2);
        if (waveShapeEditor != nullptr) waveShapeEditor->setBounds (waveArea);
        if (waveformPreview != nullptr) waveformPreview->setBounds (waveArea);
    }

    layoutKnobRow (area.removeFromTop (92), 5, [this] (int i, juce::Rectangle<int> knobArea)
    {
        juce::Slider* sliders[] { volumeSlider.get(), panSlider.get(), &octaveSlider, fineTuneSlider.get(), wtPosSlider.get() };
        juce::Label*  labels[]  { &volumeLabel, &panLabel, &octaveLabel, &fineTuneLabel, &wtPosLabel };
        sliders[i]->setBounds (knobArea.removeFromTop (knobArea.getHeight() - 16));
        labels[i]->setBounds (knobArea);
    });

    area.removeFromTop (6); // gap

    unisonLabel.setBounds (area.removeFromTop (16));
    layoutKnobRow (area.removeFromTop (92), 5, [this] (int i, juce::Rectangle<int> knobArea)
    {
        juce::Slider* sliders[] { &unisonVoicesSlider, unisonDetuneSlider.get(), unisonSpreadSlider.get(), &phaseSlider, &phaseRandSlider };
        juce::Label*  labels[]  { &unisonVoicesLabel,  &unisonDetuneLabel,  &unisonSpreadLabel,  &phaseLabel,  &phaseRandLabel };
        sliders[i]->setBounds (knobArea.removeFromTop (knobArea.getHeight() - 16));
        labels[i]->setBounds (knobArea);
    });

    area.removeFromTop (6); // gap

    envLabel.setBounds (area.removeFromTop (16));
    if (envelopeEditor != nullptr)
        envelopeEditor->setBounds (area.removeFromTop (90).reduced (2));

    area.removeFromTop (6); // gap

    layoutKnobRow (area.removeFromTop (92), 4, [this] (int i, juce::Rectangle<int> knobArea)
    {
        juce::Slider* sliders[] { &attackSlider, &decaySlider, &sustainSlider, &releaseSlider };
        juce::Label*  labels[]  { &attackLabel,  &decayLabel,  &sustainLabel,  &releaseLabel };
        sliders[i]->setBounds (knobArea.removeFromTop (knobArea.getHeight() - 16));
        labels[i]->setBounds (knobArea);
    });

    area.removeFromTop (6); // gap

    lfoLabel.setBounds (area.removeFromTop (16));

    auto lfoTopRow = area.removeFromTop (36);
    if (lfoDragHandle != nullptr)
        lfoDragHandle->setBounds (lfoTopRow.removeFromLeft (36).reduced (2, 4));
    lfoEnabledButton.setBounds (lfoTopRow.removeFromLeft (40).reduced (2, 4));
    lfoSyncButton.setBounds (lfoTopRow.removeFromLeft (50).reduced (2, 4));

    area.removeFromTop (4); // gap

    if (lfoShapeEditor != nullptr)
        lfoShapeEditor->setBounds (area.removeFromTop (90).reduced (2));

    area.removeFromTop (4); // gap

    auto lfoBottomRow = area.removeFromTop (92);
    lfoWaveformBox.setBounds (lfoBottomRow.removeFromLeft (100).reduced (2, 30));

    layoutKnobRow (lfoBottomRow, 2, [this] (int i, juce::Rectangle<int> knobArea)
    {
        if (i == 0)
        {
            auto rateKnobArea = knobArea;
            if (lfoRateSlider != nullptr)
                lfoRateSlider->setBounds (rateKnobArea.removeFromTop (rateKnobArea.getHeight() - 16));
            lfoRateLabel.setBounds (rateKnobArea);
            lfoSyncDivisionBox.setBounds (knobArea.reduced (0, 30));
        }
        else
        {
            if (lfoDepthSlider != nullptr)
                lfoDepthSlider->setBounds (knobArea.removeFromTop (knobArea.getHeight() - 16));
            lfoDepthLabel.setBounds (knobArea);
        }
    });
}

OpenwaveAudioProcessorEditor::OpenwaveAudioProcessorEditor (OpenwaveAudioProcessor& p)
    : AudioProcessorEditor (&p), tooltipWindow (this), processorRef (p),
      midiKeyboard (p.getKeyboardState(), juce::MidiKeyboardComponent::horizontalKeyboard),
      presetManager (p)
{
    setLookAndFeel (&lookAndFeel);

    midiKeyboard.setColour (juce::MidiKeyboardComponent::whiteNoteColourId, juce::Colour (0xffe6e6ea));
    midiKeyboard.setColour (juce::MidiKeyboardComponent::blackNoteColourId, juce::Colour (0xff17171b));
    midiKeyboard.setColour (juce::MidiKeyboardComponent::keySeparatorLineColourId, juce::Colour (0xff000000));
    midiKeyboard.setColour (juce::MidiKeyboardComponent::keyDownOverlayColourId, juce::Colour (0xffff8c3c));
    midiKeyboard.setColour (juce::MidiKeyboardComponent::mouseOverKeyOverlayColourId, juce::Colour (0xffff8c3c).withAlpha (0.3f));

    presetPrevButton.setTooltip ("Load the previous preset.");
    presetPrevButton.onClick = [this] { presetManager.loadPrevious(); refreshPresetList(); };
    content.addAndMakeVisible (presetPrevButton);

    presetNextButton.setTooltip ("Load the next preset.");
    presetNextButton.onClick = [this] { presetManager.loadNext(); refreshPresetList(); };
    content.addAndMakeVisible (presetNextButton);

    presetBox.setEditableText (true);
    presetBox.setTooltip ("Pick a preset to load, or type a new name and click Save to save one.");
    presetBox.onChange = [this]
    {
        const auto name = presetBox.getText();
        if (presetManager.getPresetNames().contains (name) && name != presetManager.getCurrentPresetName())
            loadPresetIntoUi (name);
    };
    content.addAndMakeVisible (presetBox);

    presetSaveButton.setTooltip ("Save the current sound as a preset with the name typed above.");
    presetSaveButton.onClick = [this] { savePresetFromUi(); };
    content.addAndMakeVisible (presetSaveButton);

    presetInitButton.setTooltip ("Reset every parameter back to its default (Init) sound.");
    presetInitButton.onClick = [this] { presetManager.resetToInit(); refreshPresetList(); };
    content.addAndMakeVisible (presetInitButton);

    // Tab bar: OSC and FX behave as radio tabs (exactly one active). OSC shows the main
    // view (rack hidden), FX slides the rack up. Connected edges + an orange "on" colour
    // make them read as a tab strip and clearly show which page is active.
    oscTabButton.setTooltip ("Main oscillator / envelope / LFO view.");
    oscTabButton.setClickingTogglesState (true);
    oscTabButton.setRadioGroupId (100);
    oscTabButton.setConnectedEdges (juce::Button::ConnectedOnRight);
    oscTabButton.setColour (juce::TextButton::buttonOnColourId, juce::Colour (0xffff8c3c));
    oscTabButton.setColour (juce::TextButton::textColourOnId, juce::Colours::black);
    oscTabButton.setToggleState (true, juce::dontSendNotification);
    oscTabButton.onClick = [this] { setFxRackVisible (false); };
    content.addAndMakeVisible (oscTabButton);

    fxTabButton.setTooltip ("FX rack: 6 slots of Distortion / Reverb / EQ / Chorus / Delay.");
    fxTabButton.setClickingTogglesState (true);
    fxTabButton.setRadioGroupId (100);
    fxTabButton.setConnectedEdges (juce::Button::ConnectedOnLeft);
    fxTabButton.setColour (juce::TextButton::buttonOnColourId, juce::Colour (0xffff8c3c));
    fxTabButton.setColour (juce::TextButton::textColourOnId, juce::Colours::black);
    fxTabButton.onClick = [this] { setFxRackVisible (true); };
    content.addAndMakeVisible (fxTabButton);

    refreshPresetList();

    oscControls[0].setup (content, processorRef, 0, "OSC 1");
    oscControls[1].setup (content, processorRef, 1, "OSC 2");

    filterLabel.setText ("FILTER", juce::dontSendNotification);
    filterLabel.setJustificationType (juce::Justification::centred);
    content.addAndMakeVisible (filterLabel);

    filterTypeBox.addItemList ({ "Low-pass", "High-pass" }, 1);
    content.addAndMakeVisible (filterTypeBox);
    filterTypeAttachment = std::make_unique<ComboBoxAttachment> (processorRef.apvts, "filterType", filterTypeBox);

    filterCutoffSlider = std::make_unique<ModulatableSlider> (processorRef, OpenwaveAudioProcessor::FilterCutoff);
    filterCutoffSlider->setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    filterCutoffSlider->setTextBoxStyle (juce::Slider::TextBoxBelow, false, 70, 20);
    filterCutoffSlider->setTooltip ("Right-click to link an LFO to Cutoff.");
    content.addAndMakeVisible (*filterCutoffSlider);
    filterCutoffLabel.setText ("Cutoff", juce::dontSendNotification);
    filterCutoffLabel.setJustificationType (juce::Justification::centred);
    content.addAndMakeVisible (filterCutoffLabel);
    filterCutoffAttachment = std::make_unique<SliderAttachment> (processorRef.apvts, "filterCutoff", *filterCutoffSlider);
    filterCutoffSlider->textFromValueFunction = [] (double v)
    {
        if (v >= 1000.0)
            return juce::String (v / 1000.0, 2) + " kHz";
        return juce::String (static_cast<int> (v)) + " Hz";
    };
    filterCutoffSlider->valueFromTextFunction = [] (const juce::String& text)
    {
        const auto trimmed = text.trim();
        if (trimmed.endsWithIgnoreCase ("khz"))
            return trimmed.dropLastCharacters (3).getDoubleValue() * 1000.0;
        return trimmed.getDoubleValue();
    };
    filterCutoffSlider->updateText();

    filterResonanceSlider = std::make_unique<ModulatableSlider> (processorRef, OpenwaveAudioProcessor::FilterResonance);
    filterResonanceSlider->setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    filterResonanceSlider->setTextBoxStyle (juce::Slider::TextBoxBelow, false, 70, 20);
    filterResonanceSlider->setTooltip ("Right-click to link an LFO to Resonance.");
    content.addAndMakeVisible (*filterResonanceSlider);
    filterResonanceLabel.setText ("Resonance", juce::dontSendNotification);
    filterResonanceLabel.setJustificationType (juce::Justification::centred);
    content.addAndMakeVisible (filterResonanceLabel);
    filterResonanceAttachment = std::make_unique<SliderAttachment> (processorRef.apvts, "filterResonance", *filterResonanceSlider);
    applyDecimalFormat (*filterResonanceSlider, 2);

    for (int i = 0; i < numFxSlots; ++i)
    {
        fxSlotComponents[(size_t) i] = std::make_unique<FxSlotComponent> (processorRef, i);
        fxSlotComponents[(size_t) i]->setTooltip ("Double-click to choose an effect for this slot.");
        fxRackPanel.addAndMakeVisible (*fxSlotComponents[(size_t) i]);
    }

    voiceLabel.setText ("VOICE", juce::dontSendNotification);
    voiceLabel.setJustificationType (juce::Justification::centred);
    content.addAndMakeVisible (voiceLabel);

    voiceModeBox.addItemList ({ "Poly", "Mono" }, 1);
    voiceModeBox.setTooltip ("Poly: multiple notes at once. Mono: one note at a time, with note-priority fallback and Glide.");
    content.addAndMakeVisible (voiceModeBox);
    voiceModeAttachment = std::make_unique<ComboBoxAttachment> (processorRef.apvts, "voiceMode", voiceModeBox);

    glideTimeSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    glideTimeSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 60, 20);
    glideTimeSlider.setTooltip ("Portamento glide time between notes in Mono mode.");
    content.addAndMakeVisible (glideTimeSlider);
    glideTimeLabel.setText ("Glide", juce::dontSendNotification);
    glideTimeLabel.setJustificationType (juce::Justification::centred);
    content.addAndMakeVisible (glideTimeLabel);
    glideTimeAttachment = std::make_unique<SliderAttachment> (processorRef.apvts, "glideTime", glideTimeSlider);
    applyDecimalFormat (glideTimeSlider, 2, " s");

    content.addAndMakeVisible (midiKeyboard);

    fxRackPanel.onPaint = [this] (juce::Graphics& g)
    {
        auto bounds = fxRackPanel.getLocalBounds().toFloat();
        g.setColour (juce::Colour (0xff1e1e24));
        g.fillRoundedRectangle (bounds, 8.0f);
        g.setColour (juce::Colours::black.withAlpha (0.6f));
        g.drawRoundedRectangle (bounds, 8.0f, 1.0f);
        g.setColour (juce::Colours::white.withAlpha (0.25f));
        g.fillRoundedRectangle (bounds.removeFromTop (5.0f).withSizeKeepingCentre (40.0f, 3.0f), 1.5f);
    };
    content.addAndMakeVisible (fxRackPanel);
    fxRackPanel.toFront (false);

    content.onPaint = [this] (juce::Graphics& g) { paintContent (g); };
    content.setSize (referenceWidth, referenceHeight);
    addAndMakeVisible (content);
    layoutContent();

    setResizable (true, true);
    setResizeLimits (referenceWidth * 2 / 3, referenceHeight * 2 / 3,
                      referenceWidth * 3 / 2, referenceHeight * 3 / 2);
    if (auto* boundsConstrainer = getConstrainer())
        boundsConstrainer->setFixedAspectRatio (static_cast<double> (referenceWidth) / static_cast<double> (referenceHeight));

    setSize (referenceWidth, referenceHeight);
}

OpenwaveAudioProcessorEditor::~OpenwaveAudioProcessorEditor()
{
    setLookAndFeel (nullptr);
}

void OpenwaveAudioProcessorEditor::setFxRackVisible (bool shouldBeVisible)
{
    fxRackVisible = shouldBeVisible;

    // Keep both tab buttons' visual state in sync with the actual rack state, whichever
    // way this was triggered (either tab, or a programmatic call).
    fxTabButton.setToggleState (fxRackVisible, juce::dontSendNotification);
    oscTabButton.setToggleState (! fxRackVisible, juce::dontSendNotification);

    auto targetBounds = fxRackVisible ? fxRackShownBounds : fxRackShownBounds.withY (referenceHeight);
    juce::Desktop::getInstance().getAnimator().animateComponent (&fxRackPanel, targetBounds, 1.0f, 220, false, 1.0, 1.0);
}

void OpenwaveAudioProcessorEditor::refreshPresetList()
{
    presetBox.clear (juce::dontSendNotification);
    presetBox.addItemList (presetManager.getPresetNames(), 1);
    presetBox.setText (presetManager.getCurrentPresetName(), juce::dontSendNotification);
}

void OpenwaveAudioProcessorEditor::loadPresetIntoUi (const juce::String& name)
{
    presetManager.loadPreset (name);
    refreshPresetList();
}

void OpenwaveAudioProcessorEditor::savePresetFromUi()
{
    const auto name = presetBox.getText().trim();
    if (name.isEmpty())
        return;

    if (presetManager.savePreset (name))
        refreshPresetList();
}

void OpenwaveAudioProcessorEditor::paint (juce::Graphics& g)
{
    // content covers the whole window at every valid size (aspect ratio is locked), so this
    // is just a fallback for any rounding-induced sliver at the edges.
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));
}

void OpenwaveAudioProcessorEditor::paintContent (juce::Graphics& g)
{
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));

    g.setColour (juce::Colour (0xff1e1e24));
    for (const auto& bounds : oscPanelBounds)
        g.fillRoundedRectangle (bounds.toFloat(), 8.0f);
    for (const auto& bounds : bottomPanelBounds)
        g.fillRoundedRectangle (bounds.toFloat(), 8.0f);

    g.setColour (juce::Colours::black.withAlpha (0.6f));
    for (const auto& bounds : oscPanelBounds)
        g.drawRoundedRectangle (bounds.toFloat(), 8.0f, 1.0f);
    for (const auto& bounds : bottomPanelBounds)
        g.drawRoundedRectangle (bounds.toFloat(), 8.0f, 1.0f);
}

void OpenwaveAudioProcessorEditor::resized()
{
    // content stays at its fixed native size; only its visual transform changes, so the
    // whole UI scales as one unit instead of every row/knob needing to know the real
    // window size. Aspect ratio is locked (see the constructor), so width- and
    // height-based scale factors should already match; jmin is just a safety margin
    // against rounding while the host is mid-drag.
    const float scale = juce::jmin (static_cast<float> (getWidth())  / static_cast<float> (referenceWidth),
                                     static_cast<float> (getHeight()) / static_cast<float> (referenceHeight));
    content.setTransform (juce::AffineTransform::scale (scale));
}

void OpenwaveAudioProcessorEditor::layoutContent()
{
    auto area = content.getLocalBounds();

    // Top-left tab bar: OSC | FX (room for more tabs to the right of these).
    {
        auto navRow = area.removeFromTop (navBarHeight).reduced (8, 3);
        oscTabButton.setBounds (navRow.removeFromLeft (64));
        fxTabButton.setBounds (navRow.removeFromLeft (64));
    }

    {
        auto presetRow = area.removeFromTop (presetBarHeight).reduced (8, 2);
        presetInitButton.setBounds (presetRow.removeFromLeft (44));
        presetRow.removeFromLeft (4);
        presetPrevButton.setBounds (presetRow.removeFromLeft (28));
        presetRow.removeFromLeft (2);
        presetNextButton.setBounds (presetRow.removeFromLeft (28));
        presetRow.removeFromLeft (4);
        presetSaveButton.setBounds (presetRow.removeFromRight (60));
        presetRow.removeFromRight (4);
        presetBox.setBounds (presetRow);
    }

    // Rack drawer: starts hidden just below the visible window and slides up to cover
    // almost the whole window (everything except the nav bar, preset bar, and keyboard
    // strip) when the FX tab is toggled (see toggleFxRack()).
    fxRackShownBounds = { 8, navBarHeight + presetBarHeight,
                          referenceWidth - 16,
                          referenceHeight - keyboardAreaHeight - (navBarHeight + presetBarHeight) - 8 };
    fxRackPanel.setBounds (fxRackShownBounds.withY (referenceHeight));
    {
        // 6 short/wide rack-style slots stacked top-to-bottom, filling almost the whole
        // rack panel - each one either empty (double-click to add) or showing one effect's
        // knobs (see FxSlotComponent).
        auto slotColumn = fxRackPanel.getLocalBounds().reduced (10, 16);
        constexpr int slotGap = 6;
        const int slotHeight = (slotColumn.getHeight() - slotGap * (numFxSlots - 1)) / numFxSlots;

        for (int i = 0; i < numFxSlots; ++i)
        {
            if (fxSlotComponents[(size_t) i] != nullptr)
                fxSlotComponents[(size_t) i]->setBounds (slotColumn.removeFromTop (slotHeight));
            if (i < numFxSlots - 1)
                slotColumn.removeFromTop (slotGap);
        }
    }

    midiKeyboard.setBounds (area.removeFromBottom (100).reduced (10));

    auto bottomStrip = area.removeFromBottom (210).reduced (8, 4);
    const int bottomPanelHeight = (bottomStrip.getHeight() - 6) / 2; // 2 panels, 1x 6px gap

    bottomPanelBounds[0] = bottomStrip.removeFromTop (bottomPanelHeight);
    {
        auto voiceRow = bottomPanelBounds[0].reduced (10);
        voiceLabel.setBounds (voiceRow.removeFromLeft (60));
        voiceModeBox.setBounds (voiceRow.removeFromLeft (140).reduced (10, (voiceRow.getHeight() - 30) / 2));

        auto glideArea = voiceRow.removeFromLeft (90);
        glideTimeSlider.setBounds (glideArea.removeFromTop (glideArea.getHeight() - 16));
        glideTimeLabel.setBounds (glideArea);
    }

    bottomStrip.removeFromTop (6); // gap between panels

    bottomPanelBounds[1] = bottomStrip.removeFromTop (bottomPanelHeight);
    {
        auto filterRow = bottomPanelBounds[1].reduced (10);
        filterLabel.setBounds (filterRow.removeFromLeft (60));
        filterTypeBox.setBounds (filterRow.removeFromLeft (140).reduced (10, (filterRow.getHeight() - 30) / 2));

        auto cutoffArea = filterRow.removeFromLeft (filterRow.getWidth() / 2);
        if (filterCutoffSlider != nullptr)
            filterCutoffSlider->setBounds (cutoffArea.removeFromTop (cutoffArea.getHeight() - 16));
        filterCutoffLabel.setBounds (cutoffArea);

        if (filterResonanceSlider != nullptr)
            filterResonanceSlider->setBounds (filterRow.removeFromTop (filterRow.getHeight() - 16));
        filterResonanceLabel.setBounds (filterRow);
    }

    // OSC 1 / OSC 2 side by side, Serum-style, instead of stacked top-to-bottom.
    auto oscRow = area.reduced (8);
    const int columnWidth = (oscRow.getWidth() - 10) / 2;

    oscPanelBounds[0] = oscRow.removeFromLeft (columnWidth);
    oscControls[0].layout (oscPanelBounds[0].reduced (6));

    oscRow.removeFromLeft (10); // gap between columns
    oscPanelBounds[1] = oscRow;
    oscControls[1].layout (oscPanelBounds[1].reduced (6));
}
