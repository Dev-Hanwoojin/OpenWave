#include "PluginProcessor.h"
#include "PluginEditor.h"

namespace
{
    void addOscParameters (std::vector<std::unique_ptr<juce::RangedAudioParameter>>& params, int oscIndex)
    {
        const juce::String prefix = "osc" + juce::String (oscIndex);

        params.push_back (std::make_unique<juce::AudioParameterBool> (
            juce::ParameterID { prefix + "Enabled", 1 }, prefix + " Enabled", true));

        params.push_back (std::make_unique<juce::AudioParameterChoice> (
            juce::ParameterID { prefix + "Waveform", 1 }, prefix + " Waveform",
            juce::StringArray { "Basic Shapes", "Custom", "Wavetable" }, 0));

        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { prefix + "WtPos", 1 }, prefix + " WT Position",
            juce::NormalisableRange<float> (0.0f, 1.0f), 0.0f));

        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { prefix + "Volume", 1 }, prefix + " Volume",
            juce::NormalisableRange<float> (0.0f, 1.0f), 0.8f));

        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { prefix + "Pan", 1 }, prefix + " Pan",
            juce::NormalisableRange<float> (-1.0f, 1.0f), 0.0f));

        params.push_back (std::make_unique<juce::AudioParameterInt> (
            juce::ParameterID { prefix + "Octave", 1 }, prefix + " Octave", -4, 4, 0));

        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { prefix + "FineTune", 1 }, prefix + " Fine Tune",
            juce::NormalisableRange<float> (-100.0f, 100.0f), 0.0f));

        params.push_back (std::make_unique<juce::AudioParameterInt> (
            juce::ParameterID { prefix + "UnisonVoices", 1 }, prefix + " Unison Voices", 1, 8, 1));

        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { prefix + "UnisonDetune", 1 }, prefix + " Unison Detune",
            juce::NormalisableRange<float> (0.0f, 1.0f), 0.2f));

        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { prefix + "UnisonSpread", 1 }, prefix + " Unison Spread",
            juce::NormalisableRange<float> (0.0f, 1.0f), 0.5f));

        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { prefix + "Phase", 1 }, prefix + " Phase",
            juce::NormalisableRange<float> (0.0f, 360.0f), 0.0f));

        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { prefix + "PhaseRand", 1 }, prefix + " Phase Random",
            juce::NormalisableRange<float> (0.0f, 1.0f), 1.0f));

        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { prefix + "Attack", 1 }, prefix + " Attack",
            juce::NormalisableRange<float> (0.001f, 5.0f, 0.0f, 0.3f), 0.01f));

        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { prefix + "Decay", 1 }, prefix + " Decay",
            juce::NormalisableRange<float> (0.001f, 5.0f, 0.0f, 0.3f), 0.1f));

        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { prefix + "Sustain", 1 }, prefix + " Sustain",
            juce::NormalisableRange<float> (0.0f, 1.0f), 0.8f));

        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { prefix + "Release", 1 }, prefix + " Release",
            juce::NormalisableRange<float> (0.001f, 5.0f, 0.0f, 0.3f), 0.2f));

        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { prefix + "AttackCurve", 1 }, prefix + " Attack Curve",
            juce::NormalisableRange<float> (-1.0f, 1.0f), 0.0f));

        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { prefix + "DecayCurve", 1 }, prefix + " Decay Curve",
            juce::NormalisableRange<float> (-1.0f, 1.0f), 0.0f));

        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { prefix + "ReleaseCurve", 1 }, prefix + " Release Curve",
            juce::NormalisableRange<float> (-1.0f, 1.0f), 0.0f));

        params.push_back (std::make_unique<juce::AudioParameterBool> (
            juce::ParameterID { prefix + "LfoEnabled", 1 }, prefix + " LFO Enabled", true));

        params.push_back (std::make_unique<juce::AudioParameterChoice> (
            juce::ParameterID { prefix + "LfoWaveform", 1 }, prefix + " LFO Waveform",
            juce::StringArray { "Sine", "Triangle", "Square", "Saw", "Sample & Hold", "Custom" }, 0));

        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { prefix + "LfoRate", 1 }, prefix + " LFO Rate",
            juce::NormalisableRange<float> (0.02f, 20.0f, 0.0f, 0.35f), 5.0f));

        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { prefix + "LfoDepth", 1 }, prefix + " LFO Depth",
            juce::NormalisableRange<float> (0.0f, 1.0f), 0.5f));

        params.push_back (std::make_unique<juce::AudioParameterBool> (
            juce::ParameterID { prefix + "LfoSyncEnabled", 1 }, prefix + " LFO Sync", false));

        params.push_back (std::make_unique<juce::AudioParameterChoice> (
            juce::ParameterID { prefix + "LfoSyncDivision", 1 }, prefix + " LFO Sync Division",
            juce::StringArray { "1/16 T", "1/16", "1/16 D", "1/8 T", "1/8", "1/8 D",
                                 "1/4 T", "1/4", "1/4 D", "1/2", "1/1", "2/1" }, 7));
    }

    void addFilterParameters (std::vector<std::unique_ptr<juce::RangedAudioParameter>>& params)
    {
        params.push_back (std::make_unique<juce::AudioParameterChoice> (
            juce::ParameterID { "filterType", 1 }, "Filter Type",
            juce::StringArray { "Low-pass", "High-pass" }, 0));

        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { "filterCutoff", 1 }, "Filter Cutoff",
            juce::NormalisableRange<float> (20.0f, 20000.0f, 0.0f, 0.25f), 20000.0f));

        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { "filterResonance", 1 }, "Filter Resonance",
            juce::NormalisableRange<float> (0.1f, 10.0f, 0.0f, 0.3f), 0.7f));
    }

    void addFxSlotParameters (std::vector<std::unique_ptr<juce::RangedAudioParameter>>& params, int slotIndex)
    {
        const juce::String prefix = "fxSlot" + juce::String (slotIndex);

        params.push_back (std::make_unique<juce::AudioParameterChoice> (
            juce::ParameterID { prefix + "Type", 1 }, prefix + " Type",
            juce::StringArray { "None", "Distortion", "Reverb", "EQ", "Chorus", "Delay" }, 0));

        params.push_back (std::make_unique<juce::AudioParameterBool> (
            juce::ParameterID { prefix + "Enabled", 1 }, prefix + " Enabled", true));

        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { prefix + "DistDrive", 1 }, prefix + " Distortion Drive",
            juce::NormalisableRange<float> (1.0f, 20.0f, 0.0f, 0.4f), 5.0f));

        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { prefix + "DistMix", 1 }, prefix + " Distortion Mix",
            juce::NormalisableRange<float> (0.0f, 1.0f), 1.0f));

        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { prefix + "ReverbSize", 1 }, prefix + " Reverb Size",
            juce::NormalisableRange<float> (0.0f, 1.0f), 0.5f));

        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { prefix + "ReverbDamping", 1 }, prefix + " Reverb Damping",
            juce::NormalisableRange<float> (0.0f, 1.0f), 0.5f));

        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { prefix + "ReverbWidth", 1 }, prefix + " Reverb Width",
            juce::NormalisableRange<float> (0.0f, 1.0f), 1.0f));

        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { prefix + "ReverbMix", 1 }, prefix + " Reverb Mix",
            juce::NormalisableRange<float> (0.0f, 1.0f), 0.3f));

        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { prefix + "EqLowFreq", 1 }, prefix + " EQ Low Freq",
            juce::NormalisableRange<float> (20.0f, 500.0f, 0.0f, 0.4f), 200.0f));
        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { prefix + "EqLowGain", 1 }, prefix + " EQ Low Gain",
            juce::NormalisableRange<float> (-12.0f, 12.0f), 0.0f));
        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { prefix + "EqLowQ", 1 }, prefix + " EQ Low Q",
            juce::NormalisableRange<float> (0.1f, 10.0f, 0.0f, 0.4f), 0.707f));

        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { prefix + "EqMidFreq", 1 }, prefix + " EQ Mid Freq",
            juce::NormalisableRange<float> (200.0f, 8000.0f, 0.0f, 0.3f), 1000.0f));
        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { prefix + "EqMidGain", 1 }, prefix + " EQ Mid Gain",
            juce::NormalisableRange<float> (-12.0f, 12.0f), 0.0f));
        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { prefix + "EqMidQ", 1 }, prefix + " EQ Mid Q",
            juce::NormalisableRange<float> (0.1f, 10.0f, 0.0f, 0.4f), 0.7f));

        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { prefix + "EqHighFreq", 1 }, prefix + " EQ High Freq",
            juce::NormalisableRange<float> (2000.0f, 20000.0f, 0.0f, 0.3f), 5000.0f));
        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { prefix + "EqHighGain", 1 }, prefix + " EQ High Gain",
            juce::NormalisableRange<float> (-12.0f, 12.0f), 0.0f));
        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { prefix + "EqHighQ", 1 }, prefix + " EQ High Q",
            juce::NormalisableRange<float> (0.1f, 10.0f, 0.0f, 0.4f), 0.707f));

        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { prefix + "ChorusRate", 1 }, prefix + " Chorus Rate",
            juce::NormalisableRange<float> (0.05f, 5.0f, 0.0f, 0.4f), 1.0f));

        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { prefix + "ChorusDepth", 1 }, prefix + " Chorus Depth",
            juce::NormalisableRange<float> (0.0f, 1.0f), 0.3f));

        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { prefix + "ChorusMix", 1 }, prefix + " Chorus Mix",
            juce::NormalisableRange<float> (0.0f, 1.0f), 0.5f));

        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { prefix + "DelayTime", 1 }, prefix + " Delay Time",
            juce::NormalisableRange<float> (0.02f, 1.5f, 0.0f, 0.4f), 0.35f));

        params.push_back (std::make_unique<juce::AudioParameterBool> (
            juce::ParameterID { prefix + "DelaySyncEnabled", 1 }, prefix + " Delay Sync", false));

        params.push_back (std::make_unique<juce::AudioParameterChoice> (
            juce::ParameterID { prefix + "DelaySyncDivision", 1 }, prefix + " Delay Sync Division",
            juce::StringArray { "1/16 T", "1/16", "1/16 D", "1/8 T", "1/8", "1/8 D",
                                 "1/4 T", "1/4", "1/4 D", "1/2", "1/1", "2/1" }, 7));

        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { prefix + "DelayFeedback", 1 }, prefix + " Delay Feedback",
            juce::NormalisableRange<float> (0.0f, 0.95f), 0.35f));

        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { prefix + "DelayMix", 1 }, prefix + " Delay Mix",
            juce::NormalisableRange<float> (0.0f, 1.0f), 0.35f));
    }

    void addVoiceParameters (std::vector<std::unique_ptr<juce::RangedAudioParameter>>& params)
    {
        params.push_back (std::make_unique<juce::AudioParameterChoice> (
            juce::ParameterID { "voiceMode", 1 }, "Voice Mode",
            juce::StringArray { "Poly", "Mono" }, 1));

        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { "glideTime", 1 }, "Glide Time",
            juce::NormalisableRange<float> (0.0f, 2.0f, 0.0f, 0.4f), 0.0f));
    }
}

void computeDefaultShapeTable (std::array<std::atomic<float>, customShapeTableSize>& table)
{
    // Default shape approximates one sine cycle via a few control points.
    struct P { float x, y; };
    const P points[] = { { 0.0f, 0.0f }, { 0.25f, 1.0f }, { 0.5f, 0.0f }, { 0.75f, -1.0f }, { 1.0f, 0.0f } };

    for (int i = 0; i < customShapeTableSize; ++i)
    {
        const float x = static_cast<float> (i) / static_cast<float> (customShapeTableSize - 1);

        int segment = 0;
        while (segment < 3 && x > points[segment + 1].x)
            ++segment;

        const auto& a = points[segment];
        const auto& b = points[segment + 1];
        const float t = (x - a.x) / (b.x - a.x);
        table[(size_t) i].store (a.y + (b.y - a.y) * t, std::memory_order_relaxed);
    }
}

std::shared_ptr<WavetableFrames> createBasicShapesWavetable()
{
    // Sine -> Triangle -> Saw -> Square, ordered by increasing harmonic content
    // (matching the order most wavetable synths use for their "basic" bank) so that
    // scanning WT Pos reads as one waveform gradually growing brighter/sharper,
    // rather than jumping between unrelated shapes.
    constexpr int frameCount = 4;
    auto frames = std::make_shared<WavetableFrames> ((size_t) frameCount, std::vector<float> (wavetableFrameSize));

    for (int i = 0; i < wavetableFrameSize; ++i)
    {
        const double phase = juce::MathConstants<double>::twoPi * i / wavetableFrameSize;
        const double normalisedPhase = static_cast<double> (i) / static_cast<double> (wavetableFrameSize);

        (*frames)[0][(size_t) i] = static_cast<float> (std::sin (phase));
        (*frames)[1][(size_t) i] = static_cast<float> (2.0 * std::abs (2.0 * normalisedPhase - 1.0) - 1.0);
        (*frames)[2][(size_t) i] = static_cast<float> (2.0 * normalisedPhase - 1.0);
        (*frames)[3][(size_t) i] = normalisedPhase < 0.5 ? 1.0f : -1.0f;
    }

    return frames;
}

std::shared_ptr<WavetableFrames> createDefaultWavetable()
{
    // A simple built-in table: 8 frames morphing from sine to sawtooth, so there's
    // something musical to hear/scan through before a user imports their own .wav.
    constexpr int frameCount = 8;
    auto frames = std::make_shared<WavetableFrames> ((size_t) frameCount, std::vector<float> (wavetableFrameSize));

    for (int f = 0; f < frameCount; ++f)
    {
        const float morph = static_cast<float> (f) / static_cast<float> (frameCount - 1);

        for (int i = 0; i < wavetableFrameSize; ++i)
        {
            const double phase = juce::MathConstants<double>::twoPi * i / wavetableFrameSize;
            const float sine = static_cast<float> (std::sin (phase));
            const float saw  = 2.0f * (static_cast<float> (i) / static_cast<float> (wavetableFrameSize)) - 1.0f;
            (*frames)[(size_t) f][(size_t) i] = sine + (saw - sine) * morph;
        }
    }

    return frames;
}

void OscillatorLayer::renderNextSample (VoiceOscillatorState& voice, double sampleRate,
                                        float modVolumeMultiplier, float modPanOffset, float modFineTuneCents,
                                        float modWtPosOffset, float modUnisonDetuneOffset, float modUnisonSpreadOffset,
                                        float& outLeft, float& outRight) const
{
    const auto waveform = static_cast<OscWaveform> (static_cast<int> (waveformParam->load()));
    const float volume  = juce::jlimit (0.0f, 2.0f, volumeParam->load() * modVolumeMultiplier);
    const float basePan = juce::jlimit (-1.0f, 1.0f, panParam->load() + modPanOffset);
    const float fineTuneCents = fineTuneParam->load() + modFineTuneCents;
    const double octaveMultiplier = std::pow (2.0, static_cast<double> (octaveParam->load()));
    const double fineTuneMultiplier = std::pow (2.0, fineTuneCents / 1200.0) * octaveMultiplier;

    const int numVoices = juce::jlimit (1, maxUnisonVoices, static_cast<int> (std::round (unisonVoicesParam->load())));
    const float detuneAmount = juce::jlimit (0.0f, 1.0f, unisonDetuneParam->load() + modUnisonDetuneOffset);
    const float spreadAmount = juce::jlimit (0.0f, 1.0f, unisonSpreadParam->load() + modUnisonSpreadOffset);

    constexpr float maxDetuneCents = 25.0f;
    const float voiceGain = 1.0f / std::sqrt (static_cast<float> (numVoices));

    const float envLevel = voice.ampEnvelope.getNextSample();

    float mixLeft = 0.0f;
    float mixRight = 0.0f;

    for (int v = 0; v < numVoices; ++v)
    {
        const float normalisedPos = numVoices > 1
            ? (static_cast<float> (v) / static_cast<float> (numVoices - 1)) * 2.0f - 1.0f
            : 0.0f;

        const float detuneCents = normalisedPos * maxDetuneCents * detuneAmount;
        const double voiceFreqMultiplier = std::pow (2.0, detuneCents / 1200.0) * fineTuneMultiplier;
        const double increment = juce::MathConstants<double>::twoPi * voice.baseFrequencyHz * voiceFreqMultiplier / sampleRate;

        auto& voicePhase = voice.voicePhases[(size_t) v];
        const double normalisedVoicePhase = voicePhase / juce::MathConstants<double>::twoPi;
        const float waveSample = (waveform == OscWaveform::Custom)
            ? sampleShapeTable (customWaveTable, normalisedVoicePhase)
            : (waveform == OscWaveform::Wavetable)
                ? sampleWavetable (normalisedVoicePhase, modWtPosOffset)
                : sampleBasicShapes (normalisedVoicePhase, modWtPosOffset);
        const float raw = waveSample * envLevel * voiceGain;

        voicePhase += increment;
        if (voicePhase >= juce::MathConstants<double>::twoPi)
            voicePhase -= juce::MathConstants<double>::twoPi;

        const float voicePan = juce::jlimit (-1.0f, 1.0f, basePan + normalisedPos * spreadAmount);
        const float panAngle = (voicePan + 1.0f) * juce::MathConstants<float>::halfPi * 0.5f;

        mixLeft  += raw * std::cos (panAngle);
        mixRight += raw * std::sin (panAngle);
    }

    const float enabledGain = enabledParam->load() > 0.5f ? 1.0f : 0.0f;
    outLeft  = mixLeft * volume * enabledGain;
    outRight = mixRight * volume * enabledGain;
}

OpenwaveAudioProcessor::OpenwaveAudioProcessor()
    : AudioProcessor (BusesProperties()
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "PARAMETERS", createParameterLayout())
{
    for (int i = 0; i < numOscillators; ++i)
    {
        const juce::String prefix = "osc" + juce::String (i + 1);
        auto& osc = oscillators[(size_t) i];

        osc.enabledParam      = apvts.getRawParameterValue (prefix + "Enabled");
        osc.waveformParam     = apvts.getRawParameterValue (prefix + "Waveform");
        osc.volumeParam       = apvts.getRawParameterValue (prefix + "Volume");
        osc.panParam          = apvts.getRawParameterValue (prefix + "Pan");
        osc.octaveParam       = apvts.getRawParameterValue (prefix + "Octave");
        osc.fineTuneParam     = apvts.getRawParameterValue (prefix + "FineTune");
        osc.unisonVoicesParam = apvts.getRawParameterValue (prefix + "UnisonVoices");
        osc.unisonDetuneParam = apvts.getRawParameterValue (prefix + "UnisonDetune");
        osc.unisonSpreadParam = apvts.getRawParameterValue (prefix + "UnisonSpread");
        osc.phaseParam        = apvts.getRawParameterValue (prefix + "Phase");
        osc.phaseRandParam    = apvts.getRawParameterValue (prefix + "PhaseRand");
        osc.wtPositionParam   = apvts.getRawParameterValue (prefix + "WtPos");

        osc.attackParam       = apvts.getRawParameterValue (prefix + "Attack");
        osc.decayParam        = apvts.getRawParameterValue (prefix + "Decay");
        osc.sustainParam      = apvts.getRawParameterValue (prefix + "Sustain");
        osc.releaseParam      = apvts.getRawParameterValue (prefix + "Release");
        osc.attackCurveParam  = apvts.getRawParameterValue (prefix + "AttackCurve");
        osc.decayCurveParam   = apvts.getRawParameterValue (prefix + "DecayCurve");
        osc.releaseCurveParam = apvts.getRawParameterValue (prefix + "ReleaseCurve");

        osc.lfo.enabledParam      = apvts.getRawParameterValue (prefix + "LfoEnabled");
        osc.lfo.waveformParam     = apvts.getRawParameterValue (prefix + "LfoWaveform");
        osc.lfo.rateParam         = apvts.getRawParameterValue (prefix + "LfoRate");
        osc.lfo.depthParam        = apvts.getRawParameterValue (prefix + "LfoDepth");
        osc.lfo.syncEnabledParam  = apvts.getRawParameterValue (prefix + "LfoSyncEnabled");
        osc.lfo.syncDivisionParam = apvts.getRawParameterValue (prefix + "LfoSyncDivision");
    }

    voiceModeParam = apvts.getRawParameterValue ("voiceMode");
    glideTimeParam = apvts.getRawParameterValue ("glideTime");

    filterTypeParam      = apvts.getRawParameterValue ("filterType");
    filterCutoffParam    = apvts.getRawParameterValue ("filterCutoff");
    filterResonanceParam = apvts.getRawParameterValue ("filterResonance");

    for (int i = 0; i < numFxSlots; ++i)
    {
        const juce::String prefix = "fxSlot" + juce::String (i);
        auto& slot = fxSlots[(size_t) i];

        slot.typeParam             = apvts.getRawParameterValue (prefix + "Type");
        slot.enabledParam          = apvts.getRawParameterValue (prefix + "Enabled");
        slot.distDriveParam        = apvts.getRawParameterValue (prefix + "DistDrive");
        slot.distMixParam          = apvts.getRawParameterValue (prefix + "DistMix");
        slot.reverbSizeParam       = apvts.getRawParameterValue (prefix + "ReverbSize");
        slot.reverbDampingParam    = apvts.getRawParameterValue (prefix + "ReverbDamping");
        slot.reverbWidthParam      = apvts.getRawParameterValue (prefix + "ReverbWidth");
        slot.reverbMixParam        = apvts.getRawParameterValue (prefix + "ReverbMix");
        slot.eqLowFreqParam        = apvts.getRawParameterValue (prefix + "EqLowFreq");
        slot.eqLowGainParam        = apvts.getRawParameterValue (prefix + "EqLowGain");
        slot.eqLowQParam           = apvts.getRawParameterValue (prefix + "EqLowQ");
        slot.eqMidFreqParam        = apvts.getRawParameterValue (prefix + "EqMidFreq");
        slot.eqMidGainParam        = apvts.getRawParameterValue (prefix + "EqMidGain");
        slot.eqMidQParam           = apvts.getRawParameterValue (prefix + "EqMidQ");
        slot.eqHighFreqParam       = apvts.getRawParameterValue (prefix + "EqHighFreq");
        slot.eqHighGainParam       = apvts.getRawParameterValue (prefix + "EqHighGain");
        slot.eqHighQParam          = apvts.getRawParameterValue (prefix + "EqHighQ");
        slot.chorusRateParam       = apvts.getRawParameterValue (prefix + "ChorusRate");
        slot.chorusDepthParam      = apvts.getRawParameterValue (prefix + "ChorusDepth");
        slot.chorusMixParam        = apvts.getRawParameterValue (prefix + "ChorusMix");
        slot.delayTimeParam        = apvts.getRawParameterValue (prefix + "DelayTime");
        slot.delaySyncEnabledParam = apvts.getRawParameterValue (prefix + "DelaySyncEnabled");
        slot.delaySyncDivisionParam = apvts.getRawParameterValue (prefix + "DelaySyncDivision");
        slot.delayFeedbackParam    = apvts.getRawParameterValue (prefix + "DelayFeedback");
        slot.delayMixParam         = apvts.getRawParameterValue (prefix + "DelayMix");
    }

    for (auto& voice : voices)
        for (int o = 0; o < numOscillators; ++o)
            oscillators[(size_t) o].wireEnvelope (voice.oscStates[(size_t) o].ampEnvelope);

    for (auto& row : modConnections)
        for (auto& cell : row)
            cell.store (false, std::memory_order_relaxed);

    for (auto& v : lfoOutputValue)
        v.store (0.0f, std::memory_order_relaxed);
}

OpenwaveAudioProcessor::~OpenwaveAudioProcessor() = default;

juce::AudioProcessorValueTreeState::ParameterLayout OpenwaveAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    addOscParameters (params, 1);
    addOscParameters (params, 2);
    addFilterParameters (params);
    for (int i = 0; i < numFxSlots; ++i)
        addFxSlotParameters (params, i);
    addVoiceParameters (params);

    return { params.begin(), params.end() };
}

void OpenwaveAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;

    limiterPeakEnv = 0.0f;
    limiterEnvelope = 1.0f;
    for (auto& ch : limiterDelay)
        ch.assign (limiterLookahead, 0.0f);
    limiterDelayPos = 0;
    setLatencySamples (limiterLookahead);

    for (auto& osc : oscillators)
    {
        osc.resetLfoPhase();
        osc.lfo.updateRate (sampleRate, 120.0);
    }

    for (auto& voice : voices)
    {
        voice.midiNote = -1;
        voice.released = false;
        for (auto& oscState : voice.oscStates)
        {
            oscState.resetPhases();
            oscState.ampEnvelope.setSampleRate (sampleRate);
        }
    }

    heldNotes.clear();
    lastGlideTime = juce::jmax (0.0, static_cast<double> (glideTimeParam->load()));
    monoGlideFrequency.reset (sampleRate, juce::jmax (0.0001, lastGlideTime));

    juce::dsp::ProcessSpec spec { sampleRate, static_cast<juce::uint32> (samplesPerBlock), 2 };
    masterFilter.prepare (spec);
    masterFilter.reset();

    reverbScratch.setSize (2, samplesPerBlock, false, false, true);

    const juce::dsp::ProcessSpec monoSpec { sampleRate, static_cast<juce::uint32> (samplesPerBlock), 1 };
    const int maxDelaySamples = static_cast<int> (sampleRate * 1.5) + 32;

    for (auto& slot : fxSlots)
    {
        slot.reverb.prepare (spec);
        slot.reverb.reset();

        slot.chorus.prepare (spec);
        slot.chorus.reset();

        for (auto* filter : { &slot.eqLowL, &slot.eqLowR, &slot.eqMidL, &slot.eqMidR, &slot.eqHighL, &slot.eqHighR })
            filter->prepare (monoSpec);

        // IIR::Filter defaults to first-order (4-coefficient) identity coefficients, but
        // makeLowShelf/makePeakFilter/makeHighShelf all produce second-order (6-coefficient)
        // biquads. JUCE requires reset() after the coefficient *order* changes, not just the
        // values - skipping that (as the per-block update in processEqSlot() does, since it
        // never changes order again after this) leaves the filter's internal state sized for
        // the wrong order and it silently stops doing anything. Seed real biquad coefficients
        // here first, then reset once, so every later per-block update is same-order and safe.
        {
            auto lowCoeffs = juce::dsp::IIR::Coefficients<float>::makeLowShelf (sampleRate, 200.0f, 0.707f, 1.0f);
            auto midCoeffs = juce::dsp::IIR::Coefficients<float>::makePeakFilter (sampleRate, 1000.0f, 0.7f, 1.0f);
            auto highCoeffs = juce::dsp::IIR::Coefficients<float>::makeHighShelf (sampleRate, 5000.0f, 0.707f, 1.0f);

            *slot.eqLowL.coefficients = *lowCoeffs;   *slot.eqLowR.coefficients = *lowCoeffs;
            *slot.eqMidL.coefficients = *midCoeffs;   *slot.eqMidR.coefficients = *midCoeffs;
            *slot.eqHighL.coefficients = *highCoeffs; *slot.eqHighR.coefficients = *highCoeffs;
        }

        for (auto* filter : { &slot.eqLowL, &slot.eqLowR, &slot.eqMidL, &slot.eqMidR, &slot.eqHighL, &slot.eqHighR })
            filter->reset();

        slot.delayL.setMaximumDelayInSamples (maxDelaySamples);
        slot.delayR.setMaximumDelayInSamples (maxDelaySamples);
        slot.delayL.prepare (monoSpec);
        slot.delayR.prepare (monoSpec);
        slot.delayL.reset();
        slot.delayR.reset();
    }
}

void OpenwaveAudioProcessor::releaseResources() {}

bool OpenwaveAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}

void OpenwaveAudioProcessor::startVoice (Voice& voice, double frequencyHz, bool resetPhase, bool retriggerEnvelope)
{
    for (int o = 0; o < numOscillators; ++o)
    {
        auto& oscState = voice.oscStates[(size_t) o];
        oscState.setFrequency (frequencyHz);
        // Skip the phase reset when stealing a voice that's still audibly sounding: jumping
        // its oscillator phase mid-waveform is what causes the click/pop when fast keyboard
        // drags exceed the voice count. A fresh/silent voice has no audible signal to jump
        // from, so resetting its phase there is inaudible and keeps the Phase/Rand knobs working.
        if (resetPhase)
            oscillators[(size_t) o].triggerPhase (oscState);
        // True legato (mono, still-held note changing pitch) skips this too: re-attacking the
        // envelope on every note during a fast drag never lets Attack/Decay settle, which
        // reads as a fluttering/crackling amplitude rather than a clean pitch glide.
        if (retriggerEnvelope)
            oscState.ampEnvelope.noteOn();
    }
}

int OpenwaveAudioProcessor::allocatePolyVoice (bool& stolenWhileActive)
{
    stolenWhileActive = false;

    for (int i = 0; i < maxVoices; ++i)
    {
        auto& v = voices[(size_t) i];
        if (v.midiNote < 0)
            return i;
        if (v.released && v.isIdle())
        {
            v.midiNote = -1;
            return i;
        }
    }

    // Nothing fully idle left - every remaining candidate below is still audibly sounding.
    stolenWhileActive = true;

    for (int i = 0; i < maxVoices; ++i)
        if (voices[(size_t) i].released)
            return i;

    int oldest = 0;
    for (int i = 1; i < maxVoices; ++i)
        if (voices[(size_t) i].age < voices[(size_t) oldest].age)
            oldest = i;
    return oldest;
}

void OpenwaveAudioProcessor::handleNoteOn (int midiNoteNumber)
{
    const bool isMono = static_cast<int> (voiceModeParam->load()) == 1;

    if (isMono)
    {
        auto& voice = voices[0];

        // Dragging the mouse across the on-screen keyboard only ever holds one key down
        // at a time, so the outgoing key's note-off always arrives before the incoming
        // key's note-on - by the time we get here, heldNotes has usually already been
        // emptied by that note-off. Basing "is this a fresh start" on the voice's own
        // envelope state (rather than heldNotes bookkeeping) is what actually reflects
        // whether it's silent or still audibly sounding.
        const bool voiceWasSilent = voice.isIdle();

        heldNotes.erase (std::remove (heldNotes.begin(), heldNotes.end(), midiNoteNumber), heldNotes.end());
        heldNotes.push_back (midiNoteNumber);

        const double targetFreq = midiNoteToHz (midiNoteNumber);

        if (voiceWasSilent)
        {
            monoGlideFrequency.setCurrentAndTargetValue (targetFreq);
            voice.midiNote = midiNoteNumber;
            voice.released = false;
            startVoice (voice, targetFreq);
        }
        else
        {
            monoGlideFrequency.setTargetValue (targetFreq);
            voice.midiNote = midiNoteNumber;
            voice.released = false;
            // Still audibly sounding (e.g. mid-Release from the key you just lifted): glide
            // pitch and ramp the envelope back up from its current level (smooth, no click
            // since noteOn() always starts from currentLevel) without resetting phase
            // (which would click, same as a Poly voice steal would).
            startVoice (voice, voice.oscStates[0].baseFrequencyHz, false, true);
        }
    }
    else
    {
        bool stolenWhileActive = false;
        const int index = allocatePolyVoice (stolenWhileActive);
        auto& voice = voices[(size_t) index];
        voice.midiNote = midiNoteNumber;
        voice.released = false;
        voice.age = ++noteOnCounter;
        startVoice (voice, midiNoteToHz (midiNoteNumber), ! stolenWhileActive);
    }
}

void OpenwaveAudioProcessor::handleNoteOff (int midiNoteNumber)
{
    const bool isMono = static_cast<int> (voiceModeParam->load()) == 1;

    if (isMono)
    {
        heldNotes.erase (std::remove (heldNotes.begin(), heldNotes.end(), midiNoteNumber), heldNotes.end());
        auto& voice = voices[0];

        if (voice.midiNote != midiNoteNumber)
            return; // this note wasn't the one currently sounding

        if (! heldNotes.empty())
        {
            const int fallbackNote = heldNotes.back();
            const double targetFreq = midiNoteToHz (fallbackNote);
            monoGlideFrequency.setTargetValue (targetFreq);
            voice.midiNote = fallbackNote;
            // Same reasoning as the legato branch above: still sounding, true legato.
            startVoice (voice, voice.oscStates[0].baseFrequencyHz, false, false);
        }
        else
        {
            voice.midiNote = -1;
            for (auto& oscState : voice.oscStates)
                oscState.ampEnvelope.noteOff();
        }
    }
    else
    {
        for (auto& voice : voices)
        {
            if (voice.midiNote == midiNoteNumber && ! voice.released)
            {
                voice.released = true;
                for (auto& oscState : voice.oscStates)
                    oscState.ampEnvelope.noteOff();
            }
        }
    }
}

namespace
{
    void processDistortionSlot (EffectSlot& slot, juce::AudioBuffer<float>& buffer)
    {
        const float drive = slot.distDriveParam->load();
        const float mix = slot.distMixParam->load();
        if (mix <= 0.0001f)
            return;

        for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
        {
            auto* data = buffer.getWritePointer (ch);
            for (int i = 0; i < buffer.getNumSamples(); ++i)
            {
                const float dry = data[i];
                data[i] = dry + (std::tanh (dry * drive) - dry) * mix;
            }
        }
    }

    void processReverbSlot (EffectSlot& slot, juce::AudioBuffer<float>& buffer, juce::AudioBuffer<float>& scratch)
    {
        const int numSamples  = buffer.getNumSamples();
        const int numChannels = buffer.getNumChannels();
        const float mix = slot.reverbMixParam->load();

        // Run juce::Reverb 100% wet and do the dry/wet blend ourselves at unity gain.
        // juce::Reverb's own dry/wet mix bakes in a 2x dry and 3x wet scale factor, which
        // pushes a normal-level input well past full scale and keeps the output limiter
        // continuously engaged - the limiter then modulates the reverb's natural amplitude
        // beating into audible sideband crackle on pure tones. Blending manually keeps the
        // level bounded (dry + wet both <= input level), so the limiter can idle.
        juce::dsp::Reverb::Parameters params;
        params.roomSize = slot.reverbSizeParam->load();
        params.damping  = slot.reverbDampingParam->load();
        params.width    = slot.reverbWidthParam->load();
        params.wetLevel = 1.0f;
        params.dryLevel = 0.0f;
        slot.reverb.setParameters (params);

        // Keep a dry copy, then let the reverb overwrite `buffer` with pure wet.
        for (int ch = 0; ch < numChannels; ++ch)
            scratch.copyFrom (ch, 0, buffer, ch, 0, numSamples);

        juce::dsp::AudioBlock<float> block (buffer);
        juce::dsp::ProcessContextReplacing<float> context (block);
        slot.reverb.process (context);

        for (int ch = 0; ch < numChannels; ++ch)
        {
            auto* wet = buffer.getWritePointer (ch);
            const auto* dry = scratch.getReadPointer (ch);
            for (int i = 0; i < numSamples; ++i)
                wet[i] = dry[i] * (1.0f - mix) + wet[i] * mix;
        }
    }

    // Fully parametric 3-band EQ - recomputed every block (cheap enough at block rate; the
    // trig/log math in makeXShelf/makePeakFilter just isn't worth micro-optimising here).
    void updateEqCoefficients (EffectSlot& slot, double sampleRate)
    {
        auto lowCoeffs = juce::dsp::IIR::Coefficients<float>::makeLowShelf (
            sampleRate, slot.eqLowFreqParam->load(), slot.eqLowQParam->load(),
            juce::Decibels::decibelsToGain (slot.eqLowGainParam->load()));
        *slot.eqLowL.coefficients = *lowCoeffs;
        *slot.eqLowR.coefficients = *lowCoeffs;

        auto midCoeffs = juce::dsp::IIR::Coefficients<float>::makePeakFilter (
            sampleRate, slot.eqMidFreqParam->load(), slot.eqMidQParam->load(),
            juce::Decibels::decibelsToGain (slot.eqMidGainParam->load()));
        *slot.eqMidL.coefficients = *midCoeffs;
        *slot.eqMidR.coefficients = *midCoeffs;

        auto highCoeffs = juce::dsp::IIR::Coefficients<float>::makeHighShelf (
            sampleRate, slot.eqHighFreqParam->load(), slot.eqHighQParam->load(),
            juce::Decibels::decibelsToGain (slot.eqHighGainParam->load()));
        *slot.eqHighL.coefficients = *highCoeffs;
        *slot.eqHighR.coefficients = *highCoeffs;
    }

    void processEqSlot (EffectSlot& slot, juce::AudioBuffer<float>& buffer, double sampleRate)
    {
        updateEqCoefficients (slot, sampleRate);

        auto* left  = buffer.getWritePointer (0);
        auto* right = buffer.getNumChannels() > 1 ? buffer.getWritePointer (1) : nullptr;

        for (int i = 0; i < buffer.getNumSamples(); ++i)
        {
            left[i] = slot.eqHighL.processSample (slot.eqMidL.processSample (slot.eqLowL.processSample (left[i])));
            if (right != nullptr)
                right[i] = slot.eqHighR.processSample (slot.eqMidR.processSample (slot.eqLowR.processSample (right[i])));
        }
    }

    void processChorusSlot (EffectSlot& slot, juce::AudioBuffer<float>& buffer)
    {
        slot.chorus.setRate (slot.chorusRateParam->load());
        slot.chorus.setDepth (slot.chorusDepthParam->load());
        slot.chorus.setMix (slot.chorusMixParam->load());
        slot.chorus.setCentreDelay (7.0f);
        slot.chorus.setFeedback (0.0f);

        juce::dsp::AudioBlock<float> block (buffer);
        juce::dsp::ProcessContextReplacing<float> context (block);
        slot.chorus.process (context);
    }

    void processDelaySlot (EffectSlot& slot, juce::AudioBuffer<float>& buffer, double sampleRate, double hostBpm)
    {
        float delaySeconds = slot.delayTimeParam->load();
        if (slot.delaySyncEnabledParam->load() > 0.5f)
        {
            const int divisionIndex = juce::jlimit (0, 11, static_cast<int> (slot.delaySyncDivisionParam->load()));
            delaySeconds = static_cast<float> (lfoSyncDivisionBeats[divisionIndex] * (60.0 / hostBpm));
        }
        const float delaySamples = delaySeconds * static_cast<float> (sampleRate);
        const float feedback = slot.delayFeedbackParam->load();
        const float mix = slot.delayMixParam->load();

        slot.delayL.setDelay (delaySamples);
        slot.delayR.setDelay (delaySamples);

        auto* left  = buffer.getWritePointer (0);
        auto* right = buffer.getNumChannels() > 1 ? buffer.getWritePointer (1) : nullptr;

        for (int i = 0; i < buffer.getNumSamples(); ++i)
        {
            const float inL = left[i];
            const float wetL = slot.delayL.popSample (0);
            slot.delayL.pushSample (0, inL + wetL * feedback);
            left[i] = inL + (wetL - inL) * mix;

            if (right != nullptr)
            {
                const float inR = right[i];
                const float wetR = slot.delayR.popSample (0);
                slot.delayR.pushSample (0, inR + wetR * feedback);
                right[i] = inR + (wetR - inR) * mix;
            }
        }
    }
}

void OpenwaveAudioProcessor::processFxSlots (juce::AudioBuffer<float>& buffer, double hostBpm)
{
    for (auto& slot : fxSlots)
    {
        if (slot.enabledParam->load() <= 0.5f)
            continue; // bypassed - leave the buffer untouched, same as an empty slot

        const auto type = static_cast<RackEffectType> (static_cast<int> (slot.typeParam->load()));
        switch (type)
        {
            case RackEffectType::Distortion: processDistortionSlot (slot, buffer); break;
            case RackEffectType::Reverb:     processReverbSlot (slot, buffer, reverbScratch); break;
            case RackEffectType::EQ:         processEqSlot (slot, buffer, currentSampleRate); break;
            case RackEffectType::Chorus:     processChorusSlot (slot, buffer); break;
            case RackEffectType::Delay:      processDelaySlot (slot, buffer, currentSampleRate, hostBpm); break;
            case RackEffectType::None:
            case RackEffectType::numRackEffectTypes:
            default: break;
        }
    }
}

void OpenwaveAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();

    keyboardState.processNextMidiBuffer (midiMessages, 0, buffer.getNumSamples(), true);

    auto* left  = buffer.getWritePointer (0);
    auto* right = buffer.getNumChannels() > 1 ? buffer.getWritePointer (1) : nullptr;

    double hostBpm = 120.0;
    if (auto* currentPlayHead = getPlayHead())
    {
        if (const auto position = currentPlayHead->getPosition())
            if (const auto bpm = position->getBpm())
                hostBpm = *bpm;
    }

    const bool isMono = static_cast<int> (voiceModeParam->load()) == 1;

    const double glideTime = juce::jmax (0.0, static_cast<double> (glideTimeParam->load()));
    if (std::abs (glideTime - lastGlideTime) > 1.0e-6)
    {
        lastGlideTime = glideTime;
        monoGlideFrequency.reset (currentSampleRate, juce::jmax (0.0001, glideTime));
    }

    masterFilter.setType (static_cast<int> (filterTypeParam->load()) == 0
                              ? juce::dsp::StateVariableTPTFilterType::lowpass
                              : juce::dsp::StateVariableTPTFilterType::highpass);

    // Cross-LFO Rate modulation (the other LFO routed to this LFO's Rate target) is applied
    // at block rate using the previous block's tail output: LfoState::updateRate() only
    // recomputes the phase increment once per block, so a per-sample update isn't needed for
    // it to read as real modulation, and this avoids a same-block circular dependency
    // between the two LFOs.
    const std::array<float, numLfos> lfoOutputAtBlockStart {
        lfoOutputValue[0].load (std::memory_order_relaxed),
        lfoOutputValue[1].load (std::memory_order_relaxed)
    };

    for (int i = 0; i < numLfos; ++i)
    {
        const int otherIdx = 1 - i;
        const int rateTarget = (i == 0) ? Lfo1Rate : Lfo2Rate;
        float rateModOctaves = 0.0f;
        if (isModConnected (otherIdx, rateTarget))
            rateModOctaves = lfoOutputAtBlockStart[(size_t) otherIdx] * 2.0f; // +/-2 octaves at full depth

        oscillators[(size_t) i].lfo.updateRate (currentSampleRate, hostBpm, rateModOctaves);
    }

    int sampleIndex = 0;

    const auto renderRange = [&] (int endSample)
    {
        for (; sampleIndex < endSample; ++sampleIndex)
        {
            if (isMono && ! heldNotes.empty())
                voices[0].oscStates[0].baseFrequencyHz = voices[0].oscStates[1].baseFrequencyHz
                    = monoGlideFrequency.getNextValue();

            // Snapshot each LFO's previous-sample output before overwriting it below, so
            // cross-LFO Depth modulation reads a settled value instead of creating a
            // same-sample circular dependency between the two LFOs.
            const std::array<float, numLfos> prevLfoOutput {
                lfoOutputValue[0].load (std::memory_order_relaxed),
                lfoOutputValue[1].load (std::memory_order_relaxed)
            };

            std::array<float, numLfos> lfoContribution {};
            for (int i = 0; i < numLfos; ++i)
            {
                auto& lfo = oscillators[(size_t) i].lfo;
                const float raw = lfo.renderNextRawValue();
                const bool enabled = lfo.enabledParam->load() > 0.5f;

                const int otherIdx = 1 - i;
                const int depthTarget = (i == 0) ? Lfo1Depth : Lfo2Depth;
                float depthMod = 0.0f;
                if (isModConnected (otherIdx, depthTarget))
                    depthMod = prevLfoOutput[(size_t) otherIdx] * 0.5f;
                const float depth = juce::jlimit (0.0f, 1.0f, lfo.depthParam->load() + depthMod);

                lfoContribution[(size_t) i] = enabled ? raw * depth : 0.0f;
                lfoOutputValue[(size_t) i].store (lfoContribution[(size_t) i], std::memory_order_relaxed);
            }

            std::array<float, (size_t) numModTargets> modSum {};
            for (int lfoIdx = 0; lfoIdx < numLfos; ++lfoIdx)
                for (int t = 0; t < numModTargets; ++t)
                    if (isModConnected (lfoIdx, t))
                        modSum[(size_t) t] += lfoContribution[(size_t) lfoIdx];

            float mixLeft = 0.0f;
            float mixRight = 0.0f;

            for (auto& voice : voices)
            {
                if (voice.midiNote < 0 && voice.isIdle())
                    continue;

                for (int i = 0; i < numOscillators; ++i)
                {
                    const int base = i * numModTargetsPerOsc;
                    const float volMod    = 1.0f + modSum[(size_t) (base + 0)] * 0.5f;
                    const float panMod    = modSum[(size_t) (base + 1)];
                    const float fineMod   = modSum[(size_t) (base + 2)] * 100.0f;
                    const float wtPosMod  = modSum[(size_t) (base + 3)] * 0.5f;
                    const float detuneMod = modSum[(size_t) (base + 4)] * 0.5f;
                    const float spreadMod = modSum[(size_t) (base + 5)] * 0.5f;

                    float oscLeft = 0.0f;
                    float oscRight = 0.0f;
                    oscillators[(size_t) i].renderNextSample (voice.oscStates[(size_t) i], currentSampleRate,
                                                              volMod, panMod, fineMod,
                                                              wtPosMod, detuneMod, spreadMod,
                                                              oscLeft, oscRight);
                    mixLeft  += oscLeft;
                    mixRight += oscRight;
                }

                if (! isMono && voice.released && voice.isIdle())
                    voice.midiNote = -1;
            }

            const float cutoffMod = std::pow (2.0f, modSum[(size_t) FilterCutoff] * 4.0f); // +/-4 octaves at full depth
            masterFilter.setCutoffFrequency (juce::jlimit (20.0f, 20000.0f, filterCutoffParam->load() * cutoffMod));
            masterFilter.setResonance (juce::jlimit (0.1f, 10.0f, filterResonanceParam->load() + modSum[(size_t) FilterResonance] * 3.0f));

            // Master gain staging: two oscillators at their default 0.8 volume sum coherently
            // to ~1.6 for a single note - well over full scale. Scaling down here keeps a
            // normal patch comfortably under the output limiter's threshold, so the limiter
            // idles (constant unity gain) instead of continuously reducing gain. That matters
            // because a continuously-engaged limiter tracks the amplitude "beating" that
            // reverb introduces and turns it into audible sideband modulation on pure tones.
            constexpr float masterOutputGain = 0.5f;
            left[sampleIndex]  = masterFilter.processSample (0, mixLeft * masterOutputGain);
            if (right != nullptr)
                right[sampleIndex] = masterFilter.processSample (1, mixRight * masterOutputGain);
        }
    };

    for (const auto metadata : midiMessages)
    {
        const auto event = metadata.getMessage();
        renderRange (metadata.samplePosition);

        if (event.isNoteOn())
            handleNoteOn (event.getNoteNumber());
        else if (event.isNoteOff())
            handleNoteOff (event.getNoteNumber());
    }

    renderRange (buffer.getNumSamples());

    processFxSlots (buffer, hostBpm);

    // Master output limiter. Two stages, both designed to NOT distort sustained pure tones:
    //   1. A peak-hold level detector (limiterPeakEnv): rises instantly to a new peak, then
    //      decays slowly (~50ms). Holding the peak across the waveform's cycles is the key -
    //      a plain per-sample |x| detector drops to zero every half-cycle, which would make
    //      the gain pump up and down within each cycle, reshaping the wave and adding
    //      sideband "crackle" (worst on pure sines). Holding keeps the detected level - and
    //      therefore the gain - steady across cycles, so a limited sine just gets quieter,
    //      not distorted.
    //   2. A gain smoother (limiterEnvelope) that eases toward threshold/level. Since the
    //      detector is already steady for steady tones, the gain settles to a constant.
    // A final hard clamp catches only the brief overshoot while the gain is still easing in.
    {
        constexpr float limiterThreshold = 0.95f;
        // Peak-hold makes the detected level steady across cycles, so a fast gain attack no
        // longer chases the waveform - meaning we can attack quickly (catching the note-onset
        // transient before the hard clamp has to clip it) without reintroducing distortion.
        // The long hold keeps detector ripple tiny, so the steady-state gain is genuinely flat.
        const float peakDecay    = std::exp  (-1.0f / (0.120f * static_cast<float> (currentSampleRate)));         // ~120ms hold
        const float attackCoeff  = 1.0f - std::exp (-1.0f / (0.001f * static_cast<float> (currentSampleRate)));  // ~1ms
        const float releaseCoeff = 1.0f - std::exp (-1.0f / (0.200f * static_cast<float> (currentSampleRate)));  // ~200ms

        for (int i = 0; i < buffer.getNumSamples(); ++i)
        {
            const float in = juce::jmax (std::abs (left[i]), right != nullptr ? std::abs (right[i]) : 0.0f);
            limiterPeakEnv = juce::jmax (in, limiterPeakEnv * peakDecay);

            const float targetGain = limiterPeakEnv > limiterThreshold ? (limiterThreshold / limiterPeakEnv) : 1.0f;
            const float coeff = targetGain < limiterEnvelope ? attackCoeff : releaseCoeff;
            limiterEnvelope += (targetGain - limiterEnvelope) * coeff;

            // Swap the current input into the lookahead delay and pull the delayed sample
            // out: the gain we just computed reacts to the input that is limiterLookahead
            // samples *ahead* of what we're outputting now, so a transient is already being
            // attenuated by the time it emerges.
            const float delayedL = limiterDelay[0][(size_t) limiterDelayPos];
            limiterDelay[0][(size_t) limiterDelayPos] = left[i];
            left[i] = juce::jlimit (-1.0f, 1.0f, delayedL * limiterEnvelope);

            if (right != nullptr)
            {
                const float delayedR = limiterDelay[1][(size_t) limiterDelayPos];
                limiterDelay[1][(size_t) limiterDelayPos] = right[i];
                right[i] = juce::jlimit (-1.0f, 1.0f, delayedR * limiterEnvelope);
            }

            if (++limiterDelayPos >= limiterLookahead)
                limiterDelayPos = 0;
        }
    }
}

juce::AudioProcessorEditor* OpenwaveAudioProcessor::createEditor()
{
    return new OpenwaveAudioProcessorEditor (*this);
}

bool OpenwaveAudioProcessor::hasEditor() const { return true; }

const juce::String OpenwaveAudioProcessor::getName() const { return JucePlugin_Name; }

bool OpenwaveAudioProcessor::acceptsMidi() const { return true; }
bool OpenwaveAudioProcessor::producesMidi() const { return false; }
bool OpenwaveAudioProcessor::isMidiEffect() const { return false; }
double OpenwaveAudioProcessor::getTailLengthSeconds() const { return 0.0; }

int OpenwaveAudioProcessor::getNumPrograms() { return 1; }
int OpenwaveAudioProcessor::getCurrentProgram() { return 0; }
void OpenwaveAudioProcessor::setCurrentProgram (int) {}
const juce::String OpenwaveAudioProcessor::getProgramName (int) { return {}; }
void OpenwaveAudioProcessor::changeProgramName (int, const juce::String&) {}

namespace
{
    juce::String floatArrayToBase64 (const std::atomic<float>* data, int count)
    {
        std::vector<float> buffer ((size_t) count);
        for (int i = 0; i < count; ++i)
            buffer[(size_t) i] = data[i].load (std::memory_order_relaxed);

        juce::MemoryBlock mb (buffer.data(), buffer.size() * sizeof (float));
        return mb.toBase64Encoding();
    }

    void base64ToFloatArray (const juce::String& base64, std::atomic<float>* data, int count)
    {
        juce::MemoryBlock mb;
        if (! mb.fromBase64Encoding (base64) || mb.getSize() < (size_t) count * sizeof (float))
            return;

        const auto* src = static_cast<const float*> (mb.getData());
        for (int i = 0; i < count; ++i)
            data[i].store (src[i], std::memory_order_relaxed);
    }
}

void OpenwaveAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    if (auto xml = getFullStateXml())
        copyXmlToBinary (*xml, destData);
}

void OpenwaveAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
        setFullStateFromXml (*xml);
}

std::unique_ptr<juce::XmlElement> OpenwaveAudioProcessor::getFullStateXml()
{
    auto state = apvts.copyState();
    auto xml = state.createXml();
    if (xml == nullptr)
        return nullptr;

    for (int lfoIdx = 0; lfoIdx < numLfos; ++lfoIdx)
        for (int t = 0; t < numModTargets; ++t)
            xml->setAttribute ("modConn_" + juce::String (lfoIdx) + "_" + juce::String (t),
                                isModConnected (lfoIdx, t));

    for (int oscIdx = 0; oscIdx < numOscillators; ++oscIdx)
    {
        auto& osc = oscillators[(size_t) oscIdx];
        const juce::String oscPrefix = "osc" + juce::String (oscIdx + 1);

        xml->setAttribute (oscPrefix + "CustomWave", floatArrayToBase64 (osc.customWaveTable.data(), customShapeTableSize));
        xml->setAttribute (oscPrefix + "CustomLfo",  floatArrayToBase64 (osc.lfo.customTable.data(), customShapeTableSize));

        if (auto frames = std::atomic_load (&osc.wavetableFrames))
        {
            auto* wtXml = xml->createNewChildElement (oscPrefix + "Wavetable");
            wtXml->setAttribute ("frameCount", (int) frames->size());
            wtXml->setAttribute ("frameSize", wavetableFrameSize);

            juce::MemoryBlock raw;
            for (auto& frame : *frames)
                raw.append (frame.data(), frame.size() * sizeof (float));
            wtXml->setAttribute ("data", raw.toBase64Encoding());
        }
    }

    return xml;
}

void OpenwaveAudioProcessor::setFullStateFromXml (const juce::XmlElement& xml)
{
    for (int lfoIdx = 0; lfoIdx < numLfos; ++lfoIdx)
        for (int t = 0; t < numModTargets; ++t)
            setModConnected (lfoIdx, t,
                xml.getBoolAttribute ("modConn_" + juce::String (lfoIdx) + "_" + juce::String (t), false));

    for (int oscIdx = 0; oscIdx < numOscillators; ++oscIdx)
    {
        auto& osc = oscillators[(size_t) oscIdx];
        const juce::String oscPrefix = "osc" + juce::String (oscIdx + 1);

        base64ToFloatArray (xml.getStringAttribute (oscPrefix + "CustomWave"), osc.customWaveTable.data(), customShapeTableSize);
        base64ToFloatArray (xml.getStringAttribute (oscPrefix + "CustomLfo"), osc.lfo.customTable.data(), customShapeTableSize);

        if (auto* wtXml = xml.getChildByName (oscPrefix + "Wavetable"))
        {
            const int frameCount = wtXml->getIntAttribute ("frameCount");
            const int frameSize  = wtXml->getIntAttribute ("frameSize", wavetableFrameSize);

            juce::MemoryBlock raw;
            raw.fromBase64Encoding (wtXml->getStringAttribute ("data"));

            if (frameCount > 0 && frameSize > 0
                && raw.getSize() >= (size_t) frameCount * (size_t) frameSize * sizeof (float))
            {
                auto frames = std::make_shared<WavetableFrames> ((size_t) frameCount, std::vector<float> ((size_t) frameSize));
                const auto* src = static_cast<const float*> (raw.getData());
                for (int f = 0; f < frameCount; ++f)
                    std::copy (src + f * frameSize, src + (f + 1) * frameSize, (*frames)[(size_t) f].begin());
                osc.setWavetableFrames (frames);
            }
        }
    }

    apvts.replaceState (juce::ValueTree::fromXml (xml));
}

void OpenwaveAudioProcessor::resetToDefaultState()
{
    for (auto* param : getParameters())
        param->setValueNotifyingHost (param->getDefaultValue());

    for (int lfoIdx = 0; lfoIdx < numLfos; ++lfoIdx)
        for (int t = 0; t < numModTargets; ++t)
            setModConnected (lfoIdx, t, false);

    for (auto& osc : oscillators)
    {
        computeDefaultShapeTable (osc.customWaveTable);
        computeDefaultShapeTable (osc.lfo.customTable);
        osc.setWavetableFrames (createDefaultWavetable());
    }
}

bool OpenwaveAudioProcessor::loadWavetableFromFile (int oscIndex, const juce::File& file)
{
    juce::AudioFormatManager formatManager;
    formatManager.registerBasicFormats();

    std::unique_ptr<juce::AudioFormatReader> reader (formatManager.createReaderFor (file));
    if (reader == nullptr)
        return false;

    const int totalSamples = static_cast<int> (reader->lengthInSamples);
    if (totalSamples < wavetableFrameSize)
        return false;

    juce::AudioBuffer<float> temp (1, totalSamples);
    reader->read (&temp, 0, totalSamples, 0, true, false);

    const int frameCount = totalSamples / wavetableFrameSize;
    auto frames = std::make_shared<WavetableFrames> ((size_t) frameCount, std::vector<float> (wavetableFrameSize));
    const float* src = temp.getReadPointer (0);

    for (int f = 0; f < frameCount; ++f)
        for (int i = 0; i < wavetableFrameSize; ++i)
            (*frames)[(size_t) f][(size_t) i] = src[f * wavetableFrameSize + i];

    oscillators[(size_t) oscIndex].setWavetableFrames (frames);
    return true;
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new OpenwaveAudioProcessor();
}
