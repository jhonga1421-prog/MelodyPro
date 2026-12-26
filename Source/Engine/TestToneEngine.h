#pragma once
#include <juce_audio_basics/juce_audio_basics.h>

namespace melodypro
{
/** Sonido PROVISIONAL de la Etapa 1. Solo sirve para comprobar MIDI, polifonía y audio.
    No es una guitarra: la Etapa 2 lo sustituye por el motor de muestras. */
class TestToneEngine
{
public:
    static constexpr int numVoices = 24;

    TestToneEngine();
    void prepare (double sampleRate);
    /** Suma la salida al búfer. No reserva memoria ni accede a disco. */
    void render (juce::AudioBuffer<float>&, const juce::MidiBuffer&);
    void reset();

private:
    juce::Synthesiser synth;
};
}
