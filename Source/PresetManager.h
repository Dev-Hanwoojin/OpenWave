#pragma once

#include <juce_audio_processors/juce_audio_processors.h>

class OpenwaveAudioProcessor;

// Reads/writes whole-processor state (APVTS + mod matrix + custom shape tables +
// loaded wavetable) as standalone .owpreset XML files under the user's documents
// folder, on top of the same getFullStateXml()/setFullStateFromXml() the host
// already uses for its own state save/restore.
class PresetManager
{
public:
    explicit PresetManager (OpenwaveAudioProcessor& processorToUse);

    juce::StringArray getPresetNames() const;
    juce::String getCurrentPresetName() const { return currentPresetName; }

    bool savePreset (const juce::String& name);
    bool loadPreset (const juce::String& name);
    void loadNext();
    void loadPrevious();
    void resetToInit();

private:
    juce::File getPresetsDirectory() const;
    juce::File getPresetFile (const juce::String& name) const;

    OpenwaveAudioProcessor& processorRef;
    juce::String currentPresetName { "Init" };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PresetManager)
};
