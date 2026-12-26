#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_dsp/juce_dsp.h>
#include "Engine/TestToneEngine.h"

namespace melodypro
{
namespace ids
{
    inline constexpr const char* volume = "volume";   // dB
    inline constexpr const char* pan    = "pan";      // -1..1
    inline constexpr const char* tone   = "tone";     // Hz, filtro paso bajo
}

class MelodyProProcessor final : public juce::AudioProcessor
{
public:
    MelodyProProcessor();

    void prepareToPlay (double sampleRate, int maxBlockSize) override;
    void releaseResources() override {}
    void reset() override;
    bool isBusesLayoutSupported (const BusesLayout&) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    using juce::AudioProcessor::processBlock;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override                     { return true; }
    const juce::String getName() const override         { return "MelodyPro"; }
    bool acceptsMidi() const override                   { return true; }
    bool producesMidi() const override                  { return false; }
    double getTailLengthSeconds() const override        { return 0.2; }
    int getNumPrograms() override                       { return 1; }
    int getCurrentProgram() override                    { return 0; }
    void setCurrentProgram (int) override               {}
    const juce::String getProgramName (int) override    { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;

    juce::AudioProcessorValueTreeState parameters;
    juce::MidiKeyboardState keyboardState;

    // Comunicación sin bloqueos entre la interfaz y el hilo de audio.
    std::atomic<int> pitchWheel { 8192 }, modWheel { 0 };
    std::atomic<float> outputPeak { 0.0f };
    std::atomic<double> hostBpm { 0.0 };              // 0 = el host no informa tempo
    std::atomic<int> editorWidth { 0 };

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();

    TestToneEngine engine;
    juce::dsp::StateVariableTPTFilter<float> toneFilter;
    juce::SmoothedValue<float> leftGain, rightGain;
    juce::MidiBuffer midiScratch;
    int sentPitchWheel = 8192, sentModWheel = 0;

    std::atomic<float>* volumeValue = nullptr;
    std::atomic<float>* panValue = nullptr;
    std::atomic<float>* toneValue = nullptr;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MelodyProProcessor)
};
}
