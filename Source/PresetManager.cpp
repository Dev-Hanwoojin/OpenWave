#include "PresetManager.h"
#include "PluginProcessor.h"

namespace
{
    constexpr const char* presetFileExtension = ".owpreset";
}

PresetManager::PresetManager (OpenwaveAudioProcessor& processorToUse)
    : processorRef (processorToUse)
{
    getPresetsDirectory().createDirectory();
}

juce::File PresetManager::getPresetsDirectory() const
{
    return juce::File::getSpecialLocation (juce::File::userDocumentsDirectory)
                .getChildFile ("Openwave")
                .getChildFile ("Presets");
}

juce::File PresetManager::getPresetFile (const juce::String& name) const
{
    return getPresetsDirectory().getChildFile (name + presetFileExtension);
}

juce::StringArray PresetManager::getPresetNames() const
{
    juce::StringArray names;
    for (const auto& file : getPresetsDirectory().findChildFiles (
             juce::File::findFiles, false, juce::String ("*") + presetFileExtension))
        names.add (file.getFileNameWithoutExtension());

    names.sort (true);
    return names;
}

bool PresetManager::savePreset (const juce::String& name)
{
    if (name.isEmpty())
        return false;

    auto xml = processorRef.getFullStateXml();
    if (xml == nullptr || ! xml->writeTo (getPresetFile (name)))
        return false;

    currentPresetName = name;
    return true;
}

bool PresetManager::loadPreset (const juce::String& name)
{
    auto file = getPresetFile (name);
    if (! file.existsAsFile())
        return false;

    auto xml = juce::XmlDocument::parse (file);
    if (xml == nullptr)
        return false;

    processorRef.setFullStateFromXml (*xml);
    currentPresetName = name;
    return true;
}

void PresetManager::loadNext()
{
    const auto names = getPresetNames();
    if (names.isEmpty())
        return;

    const int currentIndex = names.indexOf (currentPresetName);
    const int nextIndex = (currentIndex < 0) ? 0 : (currentIndex + 1) % names.size();
    loadPreset (names[nextIndex]);
}

void PresetManager::loadPrevious()
{
    const auto names = getPresetNames();
    if (names.isEmpty())
        return;

    const int currentIndex = names.indexOf (currentPresetName);
    const int prevIndex = (currentIndex < 0) ? 0 : (currentIndex - 1 + names.size()) % names.size();
    loadPreset (names[prevIndex]);
}

void PresetManager::resetToInit()
{
    processorRef.resetToDefaultState();
    currentPresetName = "Init";
}
