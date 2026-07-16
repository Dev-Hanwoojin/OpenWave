#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_dsp/juce_dsp.h>
#include <juce_audio_formats/juce_audio_formats.h>
#include <array>
#include <vector>
#include <memory>
#include <algorithm>

// The oscillator's sound source: a built-in 4-frame table (Sine/Saw/Square/Triangle,
// scanned via WT Pos), a hand-drawn single-cycle shape, or a loaded multi-frame .wav
// wavetable (also scanned via WT Pos).
enum class OscWaveform
{
    BasicShapes = 0,
    Custom,
    Wavetable
};

constexpr int wavetableFrameSize = 2048;
using WavetableFrames = std::vector<std::vector<float>>;

inline float interpolateTable (const float* table, int size, double normalisedPhase)
{
    const float pos = static_cast<float> (normalisedPhase) * static_cast<float> (size - 1);
    const int idx0 = static_cast<int> (pos);
    const int idx1 = juce::jmin (idx0 + 1, size - 1);
    const float frac = pos - static_cast<float> (idx0);
    return table[idx0] + (table[idx1] - table[idx0]) * frac;
}

// Picks ONE frame out of a wavetable using wtPos (0..1) - dividing the range into
// frameCount equal steps and snapping to whichever step wtPos falls in (no blending
// between adjacent frames). Shared by the built-in Basic Shapes table and any loaded
// .wav wavetable.
inline float sampleWavetableFrames (const WavetableFrames& frames, float wtPos, double normalisedPhase)
{
    if (frames.empty())
        return 0.0f;

    const int frameCount = static_cast<int> (frames.size());
    const float clampedPos = juce::jlimit (0.0f, 1.0f, wtPos);
    const int frameIndex = juce::jlimit (0, frameCount - 1,
        static_cast<int> (clampedPos * static_cast<float> (frameCount)));

    const auto& f = frames[(size_t) frameIndex];
    return interpolateTable (f.data(), static_cast<int> (f.size()), normalisedPhase);
}

std::shared_ptr<WavetableFrames> createDefaultWavetable();
std::shared_ptr<WavetableFrames> createBasicShapesWavetable();

enum class LfoWaveform
{
    Sine = 0,
    Triangle,
    Square,
    Saw,
    SampleHold,
    Custom
};

static constexpr int customShapeTableSize = 128;
static constexpr int maxUnisonVoices = 8;

// The FX rack: numFxSlots slots, each independently set to any one effect type (or
// None/empty). Slots process serially in order. Every slot carries parameters/DSP state
// for every effect type it might hold (APVTS parameters can't be created dynamically at
// runtime), but only the currently-selected type's processing actually runs.
static constexpr int numFxSlots = 6;

enum class RackEffectType
{
    None = 0,
    Distortion,
    Reverb,
    EQ,
    Chorus,
    Delay,
    numRackEffectTypes
};

struct EffectSlot
{
    std::atomic<float>* typeParam    = nullptr;
    std::atomic<float>* enabledParam = nullptr; // per-slot bypass, independent of type

    std::atomic<float>* distDriveParam = nullptr;
    std::atomic<float>* distMixParam   = nullptr;

    std::atomic<float>* reverbSizeParam    = nullptr;
    std::atomic<float>* reverbDampingParam = nullptr;
    std::atomic<float>* reverbWidthParam   = nullptr;
    std::atomic<float>* reverbMixParam     = nullptr;
    juce::dsp::Reverb reverb;

    // Fully parametric 3-band EQ (low shelf / mid peak / high shelf), each with its own
    // Freq/Gain/Q.
    std::atomic<float>* eqLowFreqParam  = nullptr;
    std::atomic<float>* eqLowGainParam  = nullptr;
    std::atomic<float>* eqLowQParam     = nullptr;
    std::atomic<float>* eqMidFreqParam  = nullptr;
    std::atomic<float>* eqMidGainParam  = nullptr;
    std::atomic<float>* eqMidQParam     = nullptr;
    std::atomic<float>* eqHighFreqParam = nullptr;
    std::atomic<float>* eqHighGainParam = nullptr;
    std::atomic<float>* eqHighQParam    = nullptr;
    juce::dsp::IIR::Filter<float> eqLowL, eqLowR, eqMidL, eqMidR, eqHighL, eqHighR;

    std::atomic<float>* chorusRateParam  = nullptr;
    std::atomic<float>* chorusDepthParam = nullptr;
    std::atomic<float>* chorusMixParam   = nullptr;
    juce::dsp::Chorus<float> chorus;

    std::atomic<float>* delayTimeParam         = nullptr;
    std::atomic<float>* delaySyncEnabledParam  = nullptr;
    std::atomic<float>* delaySyncDivisionParam = nullptr;
    std::atomic<float>* delayFeedbackParam     = nullptr;
    std::atomic<float>* delayMixParam          = nullptr;
    juce::dsp::DelayLine<float> delayL { 96000 }, delayR { 96000 };
};

// LFO tempo-sync divisions, in quarter-note beats per LFO cycle. Order must match the
// "1/16T,1/16,1/16D,1/8T,1/8,1/8D,1/4T,1/4,1/4D,1/2,1/1,2/1" combo box item list.
static constexpr float lfoSyncDivisionBeats[12] = {
    0.25f * (2.0f / 3.0f), 0.25f, 0.25f * 1.5f,
    0.5f  * (2.0f / 3.0f), 0.5f,  0.5f  * 1.5f,
    1.0f  * (2.0f / 3.0f), 1.0f,  1.0f  * 1.5f,
    2.0f, 4.0f, 8.0f
};

void computeDefaultShapeTable (std::array<std::atomic<float>, customShapeTableSize>& table);

inline float sampleShapeTable (const std::array<std::atomic<float>, customShapeTableSize>& table, double normalisedPhase)
{
    const float pos = static_cast<float> (normalisedPhase) * static_cast<float> (customShapeTableSize - 1);
    const int idx0 = static_cast<int> (pos);
    const int idx1 = juce::jmin (idx0 + 1, customShapeTableSize - 1);
    const float frac = pos - static_cast<float> (idx0);
    const float v0 = table[(size_t) idx0].load (std::memory_order_relaxed);
    const float v1 = table[(size_t) idx1].load (std::memory_order_relaxed);
    return v0 + (v1 - v0) * frac;
}

// One LFO per oscillator slot. Shared/global: its phase keeps evolving continuously and
// is NOT reset per voice, so every voice of a given oscillator hears the same modulation
// at any instant (the common default behaviour for synth LFOs).
struct LfoState
{
    double phase = 0.0;
    double phaseIncrement = 0.0;
    float heldRandomValue = 0.0f;
    juce::Random random;

    std::atomic<float>* waveformParam     = nullptr;
    std::atomic<float>* rateParam         = nullptr;
    std::atomic<float>* depthParam        = nullptr;
    std::atomic<float>* enabledParam      = nullptr;
    std::atomic<float>* syncEnabledParam  = nullptr;
    std::atomic<float>* syncDivisionParam = nullptr;

    std::array<std::atomic<float>, customShapeTableSize> customTable;

    LfoState() { computeDefaultShapeTable (customTable); }

    // rateModOctaves is a cross-LFO modulation offset (the other LFO's output, if routed
    // to this LFO's Rate target), applied as an octave shift so it behaves sensibly across
    // the whole 0.02-20Hz range rather than being lost at one end of it.
    void updateRate (double sampleRate, double hostBpm, float rateModOctaves = 0.0f)
    {
        float rateHz = rateParam->load();

        if (syncEnabledParam->load() > 0.5f)
        {
            const int divisionIndex = juce::jlimit (0, 11, static_cast<int> (syncDivisionParam->load()));
            const float beatsPerCycle = lfoSyncDivisionBeats[divisionIndex];
            rateHz = static_cast<float> ((hostBpm / 60.0) / beatsPerCycle);
        }

        rateHz = juce::jlimit (0.02f, 20.0f, rateHz * std::pow (2.0f, rateModOctaves));
        phaseIncrement = juce::MathConstants<double>::twoPi * rateHz / sampleRate;
    }

    float renderNextRawValue()
    {
        const auto waveform = static_cast<LfoWaveform> (static_cast<int> (waveformParam->load()));
        const double normalisedPhase = phase / juce::MathConstants<double>::twoPi;
        float value = 0.0f;

        switch (waveform)
        {
            case LfoWaveform::Sine:       value = static_cast<float> (std::sin (phase)); break;
            case LfoWaveform::Triangle:   value = static_cast<float> (2.0 * std::abs (2.0 * normalisedPhase - 1.0) - 1.0); break;
            case LfoWaveform::Square:     value = normalisedPhase < 0.5 ? 1.0f : -1.0f; break;
            case LfoWaveform::Saw:        value = static_cast<float> (2.0 * normalisedPhase - 1.0); break;
            case LfoWaveform::SampleHold: value = heldRandomValue; break;
            case LfoWaveform::Custom:     value = sampleShapeTable (customTable, normalisedPhase); break;
        }

        phase += phaseIncrement;
        if (phase >= juce::MathConstants<double>::twoPi)
        {
            phase -= juce::MathConstants<double>::twoPi;
            if (waveform == LfoWaveform::SampleHold)
                heldRandomValue = random.nextFloat() * 2.0f - 1.0f;
        }

        return value;
    }
};

// A 4-stage (Attack/Decay/Sustain/Release) envelope, like juce::ADSR, but each of the
// Attack/Decay/Release segments can be bent from linear towards logarithmic or
// exponential via a per-segment curve parameter (-1..1, 0 = linear), matching Serum's
// draggable envelope curve handles. One instance per voice; its attack/decay/etc
// parameter pointers are wired to point at a shared OscillatorLayer's parameters.
struct CurveEnvelope
{
    enum class Stage { Idle, Attack, Decay, Sustain, Release };

    Stage stage = Stage::Idle;
    double sampleRate = 44100.0;
    float currentLevel = 0.0f;
    float segmentStartLevel = 0.0f;
    float segmentTargetLevel = 0.0f;
    double segmentProgress = 0.0;
    double segmentIncrement = 0.0;

    std::atomic<float>* attackParam       = nullptr;
    std::atomic<float>* decayParam        = nullptr;
    std::atomic<float>* sustainParam      = nullptr;
    std::atomic<float>* releaseParam      = nullptr;
    std::atomic<float>* attackCurveParam  = nullptr;
    std::atomic<float>* decayCurveParam   = nullptr;
    std::atomic<float>* releaseCurveParam = nullptr;

    void setSampleRate (double sr) { sampleRate = sr; }

    static float applyCurve (float t, float curveParam)
    {
        const float exponent = std::pow (2.0f, -curveParam * 2.0f); // curveParam -1..1 -> exponent ~4..0.25
        return std::pow (juce::jlimit (0.0f, 1.0f, t), exponent);
    }

    void noteOn()
    {
        stage = Stage::Attack;
        segmentStartLevel = currentLevel;
        segmentTargetLevel = 1.0f;
        segmentProgress = 0.0;
        const float attackTime = juce::jmax (0.001f, attackParam->load());
        segmentIncrement = 1.0 / (attackTime * sampleRate);
    }

    void noteOff()
    {
        stage = Stage::Release;
        segmentStartLevel = currentLevel;
        segmentTargetLevel = 0.0f;
        segmentProgress = 0.0;
        const float releaseTime = juce::jmax (0.001f, releaseParam->load());
        segmentIncrement = 1.0 / (releaseTime * sampleRate);
    }

    float getNextSample()
    {
        if (stage == Stage::Idle)
            return currentLevel;

        if (stage == Stage::Sustain)
        {
            currentLevel = juce::jlimit (0.0f, 1.0f, sustainParam->load());
            return currentLevel;
        }

        segmentProgress += segmentIncrement;

        if (segmentProgress >= 1.0)
        {
            currentLevel = segmentTargetLevel;
            segmentProgress = 0.0;

            if (stage == Stage::Attack)
            {
                stage = Stage::Decay;
                segmentStartLevel = currentLevel;
                segmentTargetLevel = juce::jlimit (0.0f, 1.0f, sustainParam->load());
                const float decayTime = juce::jmax (0.001f, decayParam->load());
                segmentIncrement = 1.0 / (decayTime * sampleRate);
            }
            else if (stage == Stage::Decay)
            {
                stage = Stage::Sustain;
            }
            else if (stage == Stage::Release)
            {
                stage = Stage::Idle;
            }

            return currentLevel;
        }

        float curveParam = 0.0f;
        if (stage == Stage::Attack)       curveParam = attackCurveParam->load();
        else if (stage == Stage::Decay)   curveParam = decayCurveParam->load();
        else if (stage == Stage::Release) curveParam = releaseCurveParam->load();

        const float shapedT = applyCurve (static_cast<float> (segmentProgress), curveParam);
        currentLevel = segmentStartLevel + (segmentTargetLevel - segmentStartLevel) * shapedT;
        return currentLevel;
    }
};

// Per-voice, per-oscillator playback state: unison phases, current frequency, the phase
// randomiser, and this voice's own amp envelope. Everything else (waveform choice, volume,
// pan, unison settings, custom tables, the LFO) lives in the shared OscillatorLayer and is
// read by every voice.
struct VoiceOscillatorState
{
    std::array<double, maxUnisonVoices> voicePhases {};
    double baseFrequencyHz = 440.0;
    juce::Random phaseRandom;
    CurveEnvelope ampEnvelope;

    void setFrequency (double frequencyHz) { baseFrequencyHz = frequencyHz; }
    void resetPhases() { voicePhases.fill (0.0); }
};

struct OscillatorLayer
{
    std::atomic<float>* enabledParam       = nullptr;
    std::atomic<float>* waveformParam      = nullptr;
    std::atomic<float>* volumeParam        = nullptr;
    std::atomic<float>* panParam           = nullptr;
    std::atomic<float>* octaveParam        = nullptr;
    std::atomic<float>* fineTuneParam      = nullptr;
    std::atomic<float>* unisonVoicesParam  = nullptr;
    std::atomic<float>* unisonDetuneParam  = nullptr;
    std::atomic<float>* unisonSpreadParam  = nullptr;

    std::atomic<float>* phaseParam     = nullptr; // degrees, 0-360
    std::atomic<float>* phaseRandParam = nullptr; // 0-1 (0-100%)

    std::array<std::atomic<float>, customShapeTableSize> customWaveTable;

    std::shared_ptr<WavetableFrames> wavetableFrames;
    std::shared_ptr<WavetableFrames> basicShapesFrames;
    std::atomic<float>* wtPositionParam = nullptr;

    LfoState lfo;

    // Envelope parameter pointers, shared by every voice's own CurveEnvelope instance
    // (see wireEnvelope()).
    std::atomic<float>* attackParam       = nullptr;
    std::atomic<float>* decayParam        = nullptr;
    std::atomic<float>* sustainParam      = nullptr;
    std::atomic<float>* releaseParam      = nullptr;
    std::atomic<float>* attackCurveParam  = nullptr;
    std::atomic<float>* decayCurveParam   = nullptr;
    std::atomic<float>* releaseCurveParam = nullptr;

    OscillatorLayer()
    {
        computeDefaultShapeTable (customWaveTable);
        wavetableFrames = createDefaultWavetable();
        basicShapesFrames = createBasicShapesWavetable();
    }

    void setWavetableFrames (std::shared_ptr<WavetableFrames> newFrames)
    {
        std::atomic_store (&wavetableFrames, std::move (newFrames));
    }

    float sampleWavetable (double normalisedPhase, float wtPosModOffset = 0.0f) const
    {
        auto frames = std::atomic_load (&wavetableFrames);
        if (frames == nullptr)
            return 0.0f;
        const float wtPos = juce::jlimit (0.0f, 1.0f, wtPositionParam->load() + wtPosModOffset);
        return sampleWavetableFrames (*frames, wtPos, normalisedPhase);
    }

    float sampleBasicShapes (double normalisedPhase, float wtPosModOffset = 0.0f) const
    {
        const float wtPos = juce::jlimit (0.0f, 1.0f, wtPositionParam->load() + wtPosModOffset);
        return sampleWavetableFrames (*basicShapesFrames, wtPos, normalisedPhase);
    }

    // Samples whatever this oscillator is currently set to produce, for the editor's
    // live waveform preview. Safe to call from the message thread.
    float previewSample (double normalisedPhase) const
    {
        const auto waveform = static_cast<OscWaveform> (static_cast<int> (waveformParam->load()));
        if (waveform == OscWaveform::Custom)    return sampleShapeTable (customWaveTable, normalisedPhase);
        if (waveform == OscWaveform::Wavetable) return sampleWavetable (normalisedPhase);
        return sampleBasicShapes (normalisedPhase);
    }

    void resetLfoPhase() { lfo.phase = 0.0; }

    void wireEnvelope (CurveEnvelope& env) const
    {
        env.attackParam       = attackParam;
        env.decayParam        = decayParam;
        env.sustainParam      = sustainParam;
        env.releaseParam      = releaseParam;
        env.attackCurveParam  = attackCurveParam;
        env.decayCurveParam   = decayCurveParam;
        env.releaseCurveParam = releaseCurveParam;
    }

    // Called on every MIDI note-on: sets the voice's starting phase to the Phase knob's
    // position, jittered independently per unison voice by up to +/- Rand * 360 degrees.
    // Randomising per voice (rather than using one shared offset) is what keeps a wide
    // unison stack from phasing/cancelling identically on every note.
    void triggerPhase (VoiceOscillatorState& voice) const
    {
        const double baseRadians = (phaseParam->load() / 360.0) * juce::MathConstants<double>::twoPi;
        const float randAmount = juce::jlimit (0.0f, 1.0f, phaseRandParam->load());

        for (auto& voicePhase : voice.voicePhases)
        {
            double phase = baseRadians;
            if (randAmount > 0.0f)
                phase += voice.phaseRandom.nextDouble() * juce::MathConstants<double>::twoPi * randAmount;

            voicePhase = std::fmod (phase, juce::MathConstants<double>::twoPi);
        }
    }

    // Renders one sample of the given voice, mixing all unison voices and applying that
    // voice's own amp envelope. modVolumeMultiplier/modPanOffset/modFineTuneCents/
    // modWtPosOffset/modUnisonDetuneOffset/modUnisonSpreadOffset come from the processor's
    // modulation matrix (summed LFO contributions routed to this oscillator's targets).
    void renderNextSample (VoiceOscillatorState& voice, double sampleRate,
                           float modVolumeMultiplier, float modPanOffset, float modFineTuneCents,
                           float modWtPosOffset, float modUnisonDetuneOffset, float modUnisonSpreadOffset,
                           float& outLeft, float& outRight) const;
};

class OpenwaveAudioProcessor : public juce::AudioProcessor
{
public:
    OpenwaveAudioProcessor();
    ~OpenwaveAudioProcessor() override;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    const juce::String getName() const override;
    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    // Full processor state (APVTS + mod matrix + custom shape tables + loaded
    // wavetable), shared by the host state save/restore above and by PresetManager
    // for standalone .owpreset files.
    std::unique_ptr<juce::XmlElement> getFullStateXml();
    void setFullStateFromXml (const juce::XmlElement& xml);

    // Resets every parameter to its default value and every custom table/wavetable
    // to its built-in default. Used for the "Init" preset.
    void resetToDefaultState();

    juce::MidiKeyboardState& getKeyboardState() { return keyboardState; }

    std::atomic<float>* getCustomLfoTable (int oscIndex)
    {
        return oscillators[(size_t) oscIndex].lfo.customTable.data();
    }

    std::atomic<float>* getCustomOscTable (int oscIndex)
    {
        return oscillators[(size_t) oscIndex].customWaveTable.data();
    }

    // Samples the oscillator's currently active source (Basic Shapes/Custom/Wavetable,
    // including WT Pos) for the editor's live waveform preview.
    float previewOscWaveform (int oscIndex, double normalisedPhase) const
    {
        return oscillators[(size_t) oscIndex].previewSample (normalisedPhase);
    }

    // Loads a mono/stereo (left channel used) .wav file, splits it into fixed-size frames
    // (wavetableFrameSize samples each, the common single-cycle-per-frame convention used
    // by Serum/Vital-style wavetables), and hands it to the given oscillator. Called from
    // the message thread (e.g. a file chooser callback) - safe to call while audio is running.
    bool loadWavetableFromFile (int oscIndex, const juce::File& file);

    // --- Modulation matrix: any LFO can be routed to any of the targets below ---
    enum ModTarget
    {
        Osc1Volume = 0, Osc1Pan, Osc1FineTune, Osc1WtPos, Osc1UnisonDetune, Osc1UnisonSpread,
        Osc2Volume,     Osc2Pan, Osc2FineTune, Osc2WtPos, Osc2UnisonDetune, Osc2UnisonSpread,
        FilterCutoff, FilterResonance,
        Lfo1Rate, Lfo1Depth,
        Lfo2Rate, Lfo2Depth,
        numModTargets
    };

    // Number of mod-target "slots" per oscillator above (Volume/Pan/FineTune/WtPos/
    // UnisonDetune/UnisonSpread) - used to compute an oscillator's base target index.
    static constexpr int numModTargetsPerOsc = 6;

    static constexpr int numLfos = 2;

    int getNumLfos() const { return numLfos; }

    bool isModConnected (int lfoIndex, int target) const
    {
        return modConnections[(size_t) lfoIndex][(size_t) target].load (std::memory_order_relaxed);
    }

    void setModConnected (int lfoIndex, int target, bool connected)
    {
        modConnections[(size_t) lfoIndex][(size_t) target].store (connected, std::memory_order_relaxed);
    }

    // Live LFO output (post rate/waveform, post Depth, pre-routing), updated every sample.
    // The UI reads this at ~60fps to animate a modulation indicator on connected knobs.
    float getLfoOutputValue (int lfoIndex) const
    {
        return lfoOutputValue[(size_t) lfoIndex].load (std::memory_order_relaxed);
    }

    juce::AudioProcessorValueTreeState apvts;

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    juce::MidiKeyboardState keyboardState;
    double currentSampleRate = 44100.0;

    juce::dsp::StateVariableTPTFilter<float> masterFilter;
    std::atomic<float>* filterTypeParam       = nullptr;
    std::atomic<float>* filterCutoffParam     = nullptr;
    std::atomic<float>* filterResonanceParam  = nullptr;

    std::array<EffectSlot, numFxSlots> fxSlots;

    static constexpr int numOscillators = 2;
    std::array<OscillatorLayer, numOscillators> oscillators; // shared config: knobs, tables, LFO

    std::array<std::array<std::atomic<bool>, (size_t) numModTargets>, numLfos> modConnections;
    std::array<std::atomic<float>, numLfos> lfoOutputValue {};

    // --- Voices (Poly mode uses all of these; Mono mode only ever uses voices[0]) ---
    static constexpr int maxVoices = 16;

    struct Voice
    {
        int midiNote = -1;
        bool released = false;
        juce::int64 age = 0;
        std::array<VoiceOscillatorState, numOscillators> oscStates;

        bool isIdle() const
        {
            for (auto& oscState : oscStates)
                if (oscState.ampEnvelope.stage != CurveEnvelope::Stage::Idle)
                    return false;
            return true;
        }
    };

    std::array<Voice, maxVoices> voices;
    juce::int64 noteOnCounter = 0;

    // Master output limiter state (see processBlock), persisting across blocks:
    // limiterPeakEnv is a peak-hold level detector (holds the peak across audio cycles so
    // the gain doesn't chase individual waveform cycles - chasing them distorts the wave
    // and adds sideband "crackle" on pure tones); limiterEnvelope is the smoothed gain.
    float limiterPeakEnv = 0.0f;
    float limiterEnvelope = 1.0f;

    // Lookahead delay for the limiter: the detector reads the (undelayed) input while the
    // output is delayed by limiterLookahead samples, so the gain is already pulled down
    // before a transient reaches the output - eliminating the brief clip/tick when a note
    // onset lands on top of an already-loud bed (reverb tail, held chord).
    static constexpr int limiterLookahead = 96; // ~2ms at 48kHz
    std::array<std::vector<float>, 2> limiterDelay;
    int limiterDelayPos = 0;

    // Scratch buffer for the reverb slot's manual dry/wet blend (holds the dry copy while
    // the reverb runs fully-wet in place). Sized in prepareToPlay to avoid audio-thread
    // allocation.
    juce::AudioBuffer<float> reverbScratch;

    std::atomic<float>* voiceModeParam = nullptr; // 0 = Poly, 1 = Mono
    std::atomic<float>* glideTimeParam = nullptr;

    std::vector<int> heldNotes; // mono note-priority stack, most recently pressed at the back
    juce::SmoothedValue<double> monoGlideFrequency { 440.0 };
    double lastGlideTime = -1.0; // only re-applied when changed, so an in-flight glide never gets snapped

    static double midiNoteToHz (int noteNumber) { return juce::MidiMessage::getMidiNoteInHertz (noteNumber); }

    int allocatePolyVoice (bool& stolenWhileActive);
    void startVoice (Voice& voice, double frequencyHz, bool resetPhase = true, bool retriggerEnvelope = true);
    void processFxSlots (juce::AudioBuffer<float>& buffer, double hostBpm);

    void handleNoteOn (int midiNoteNumber);
    void handleNoteOff (int midiNoteNumber);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (OpenwaveAudioProcessor)
};
