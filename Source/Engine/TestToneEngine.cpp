#include "TestToneEngine.h"

namespace melodypro
{
namespace
{
struct TestSound final : juce::SynthesiserSound
{
    bool appliesToNote (int) override    { return true; }
    bool appliesToChannel (int) override { return true; }
};

class TestVoice final : public juce::SynthesiserVoice
{
public:
    bool canPlaySound (juce::SynthesiserSound* s) override { return dynamic_cast<TestSound*> (s) != nullptr; }

    void startNote (int note, float velocity, juce::SynthesiserSound*, int wheel) override
    {
        noteNumber = note;
        level = 0.18f * velocity;
        phase = lfoPhase = 0.0;
        pitchWheelMoved (wheel);
        envelope.setSampleRate (getSampleRate());
        envelope.setParameters ({ 0.004f, 1.2f, 0.25f, 0.18f });
        envelope.noteOn();
    }

    void stopNote (float, bool allowTailOff) override
    {
        if (allowTailOff) { envelope.noteOff(); return; }
        envelope.reset();
        clearCurrentNote();
    }

    // Rango de +/- 2 semitonos.
    void pitchWheelMoved (int value) override { bendSemitones = 2.0 * (value - 8192) / 8192.0; }

    void controllerMoved (int controller, int value) override
    {
        if (controller == 1) vibrato = value / 127.0;
    }

    void renderNextBlock (juce::AudioBuffer<float>& out, int start, int num) override
    {
        if (! isVoiceActive()) return;

        const auto twoPi = juce::MathConstants<double>::twoPi;
        const auto baseHz = juce::MidiMessage::getMidiNoteInHertz (noteNumber);

        for (int i = start; i < start + num; ++i)
        {
            const auto semis = bendSemitones + 0.35 * vibrato * std::sin (lfoPhase);
            lfoPhase = std::fmod (lfoPhase + twoPi * 5.5 / getSampleRate(), twoPi);

            const auto env = envelope.getNextSample();
            const auto s = (float) (std::sin (phase) + 0.35 * std::sin (2.0 * phase)
                                    + 0.15 * std::sin (3.0 * phase)) * level * env;
            phase = std::fmod (phase + twoPi * baseHz * std::pow (2.0, semis / 12.0) / getSampleRate(), twoPi);

            for (int ch = 0; ch < out.getNumChannels(); ++ch)
                out.addSample (ch, i, s);

            if (! envelope.isActive()) { clearCurrentNote(); break; }
        }
    }

private:
    juce::ADSR envelope;
    double phase = 0.0, lfoPhase = 0.0, bendSemitones = 0.0, vibrato = 0.0;
    float level = 0.0f;
    int noteNumber = 60;
};
}

TestToneEngine::TestToneEngine()
{
    for (int i = 0; i < numVoices; ++i)
        synth.addVoice (new TestVoice());
    synth.addSound (new TestSound());
}

void TestToneEngine::prepare (double sampleRate) { synth.setCurrentPlaybackSampleRate (sampleRate); }
void TestToneEngine::reset()                     { synth.allNotesOff (0, false); }

void TestToneEngine::render (juce::AudioBuffer<float>& buffer, const juce::MidiBuffer& midi)
{
    synth.renderNextBlock (buffer, midi, 0, buffer.getNumSamples());
}
}
