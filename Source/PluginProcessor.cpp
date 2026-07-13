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

    void addMasterFxParameters (std::vector<std::unique_ptr<juce::RangedAudioParameter>>& params)
    {
        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { "distortionDrive", 1 }, "Distortion Drive",
            juce::NormalisableRange<float> (1.0f, 20.0f, 0.0f, 0.4f), 5.0f));

        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { "distortionMix", 1 }, "Distortion Mix",
            juce::NormalisableRange<float> (0.0f, 1.0f), 0.0f));

        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { "reverbSize", 1 }, "Reverb Size",
            juce::NormalisableRange<float> (0.0f, 1.0f), 0.5f));

        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { "reverbMix", 1 }, "Reverb Mix",
            juce::NormalisableRange<float> (0.0f, 1.0f), 0.0f));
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
                                        float& outLeft, float& outRight) const
{
    const auto waveform = static_cast<OscWaveform> (static_cast<int> (waveformParam->load()));
    const float volume  = juce::jlimit (0.0f, 2.0f, volumeParam->load() * modVolumeMultiplier);
    const float basePan = juce::jlimit (-1.0f, 1.0f, panParam->load() + modPanOffset);
    const float fineTuneCents = fineTuneParam->load() + modFineTuneCents;
    const double octaveMultiplier = std::pow (2.0, static_cast<double> (octaveParam->load()));
    const double fineTuneMultiplier = std::pow (2.0, fineTuneCents / 1200.0) * octaveMultiplier;

    const int numVoices = juce::jlimit (1, maxUnisonVoices, static_cast<int> (std::round (unisonVoicesParam->load())));
    const float detuneAmount = unisonDetuneParam->load();
    const float spreadAmount = unisonSpreadParam->load();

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
                ? sampleWavetable (normalisedVoicePhase)
                : sampleBasicShapes (normalisedVoicePhase);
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

    distortionDriveParam = apvts.getRawParameterValue ("distortionDrive");
    distortionMixParam   = apvts.getRawParameterValue ("distortionMix");
    reverbSizeParam      = apvts.getRawParameterValue ("reverbSize");
    reverbMixParam       = apvts.getRawParameterValue ("reverbMix");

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
    addMasterFxParameters (params);
    addVoiceParameters (params);

    return { params.begin(), params.end() };
}

void OpenwaveAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;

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

    masterReverb.prepare (spec);
    masterReverb.reset();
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
    // Two oscillators at their default 0.8 volume already sum close to +/-1.6 for a single
    // note, and up to maxVoices held/overlapping notes during a fast keyboard drag stack up
    // far beyond that - without any headroom management this clips/wraps at the audio
    // device and is heard as harsh crackling. Fully transparent below the threshold (normal
    // single-note playing is untouched); only engages a soft knee for genuine overs, so it
    // never hard-clips or wraps.
    float safetyLimiter (float x)
    {
        constexpr float threshold = 0.98f;
        const float absX = std::abs (x);
        if (absX <= threshold)
            return x;

        const float over = absX - threshold;
        const float compressed = threshold + over / (1.0f + over * 4.0f);
        return x < 0.0f ? -compressed : compressed;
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

    for (auto& osc : oscillators)
        osc.lfo.updateRate (currentSampleRate, hostBpm);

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
    masterFilter.setCutoffFrequency (filterCutoffParam->load());
    masterFilter.setResonance (filterResonanceParam->load());

    int sampleIndex = 0;

    const auto renderRange = [&] (int endSample)
    {
        for (; sampleIndex < endSample; ++sampleIndex)
        {
            if (isMono && ! heldNotes.empty())
                voices[0].oscStates[0].baseFrequencyHz = voices[0].oscStates[1].baseFrequencyHz
                    = monoGlideFrequency.getNextValue();

            std::array<float, numLfos> lfoContribution {};
            for (int i = 0; i < numLfos; ++i)
            {
                auto& lfo = oscillators[(size_t) i].lfo;
                const float raw = lfo.renderNextRawValue();
                const bool enabled = lfo.enabledParam->load() > 0.5f;
                lfoContribution[(size_t) i] = enabled ? raw * lfo.depthParam->load() : 0.0f;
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
                    const int base = i * 3;
                    const float volMod  = 1.0f + modSum[(size_t) (base + 0)] * 0.5f;
                    const float panMod  = modSum[(size_t) (base + 1)];
                    const float fineMod = modSum[(size_t) (base + 2)] * 100.0f;

                    float oscLeft = 0.0f;
                    float oscRight = 0.0f;
                    oscillators[(size_t) i].renderNextSample (voice.oscStates[(size_t) i], currentSampleRate,
                                                              volMod, panMod, fineMod, oscLeft, oscRight);
                    mixLeft  += oscLeft;
                    mixRight += oscRight;
                }

                if (! isMono && voice.released && voice.isIdle())
                    voice.midiNote = -1;
            }

            left[sampleIndex] = masterFilter.processSample (0, mixLeft);
            if (right != nullptr)
                right[sampleIndex] = masterFilter.processSample (1, mixRight);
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

    const float driveAmount = distortionDriveParam->load();
    const float distMix = distortionMixParam->load();
    if (distMix > 0.0001f)
    {
        for (int i = 0; i < buffer.getNumSamples(); ++i)
        {
            const float dryL = left[i];
            left[i] = dryL + (std::tanh (dryL * driveAmount) - dryL) * distMix;

            if (right != nullptr)
            {
                const float dryR = right[i];
                right[i] = dryR + (std::tanh (dryR * driveAmount) - dryR) * distMix;
            }
        }
    }

    juce::dsp::Reverb::Parameters reverbParams;
    reverbParams.roomSize = reverbSizeParam->load();
    reverbParams.damping  = 0.5f;
    reverbParams.wetLevel = reverbMixParam->load();
    reverbParams.dryLevel = 1.0f - reverbMixParam->load();
    reverbParams.width    = 1.0f;
    masterReverb.setParameters (reverbParams);

    juce::dsp::AudioBlock<float> block (buffer);
    juce::dsp::ProcessContextReplacing<float> context (block);
    masterReverb.process (context);

    for (int i = 0; i < buffer.getNumSamples(); ++i)
    {
        left[i] = safetyLimiter (left[i]);
        if (right != nullptr)
            right[i] = safetyLimiter (right[i]);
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
