#include "PluginProcessor.h"
#include "PluginEditor.h"

namespace melodypro
{
MelodyProProcessor::MelodyProProcessor()
    : AudioProcessor (BusesProperties().withOutput ("Salida", juce::AudioChannelSet::stereo(), true)),
      parameters (*this, nullptr, "MELODYPRO", createLayout())
{
    volumeValue = parameters.getRawParameterValue (ids::volume);
    panValue    = parameters.getRawParameterValue (ids::pan);
    toneValue   = parameters.getRawParameterValue (ids::tone);
}

juce::AudioProcessorValueTreeState::ParameterLayout MelodyProProcessor::createLayout()
{
    using Float = juce::AudioParameterFloat;
    juce::NormalisableRange<float> toneRange (200.0f, 18000.0f);
    toneRange.setSkewForCentre (2500.0f);

    return { std::make_unique<Float> (juce::ParameterID { ids::volume, 1 }, "Volumen",
                                      juce::NormalisableRange<float> (-60.0f, 6.0f, 0.1f), -6.0f),
             std::make_unique<Float> (juce::ParameterID { ids::pan, 1 }, "Panorama",
                                      juce::NormalisableRange<float> (-1.0f, 1.0f, 0.01f), 0.0f),
             std::make_unique<Float> (juce::ParameterID { ids::tone, 1 }, "Tono", toneRange, 12000.0f) };
}

void MelodyProProcessor::prepareToPlay (double sampleRate, int maxBlockSize)
{
    engine.prepare (sampleRate);
    toneFilter.prepare ({ sampleRate, (juce::uint32) juce::jmax (1, maxBlockSize), 2 });
    toneFilter.setType (juce::dsp::StateVariableTPTFilterType::lowpass);
    leftGain.reset (sampleRate, 0.02);
    rightGain.reset (sampleRate, 0.02);
    midiScratch.ensureSize (4096);
    reset();
}

void MelodyProProcessor::reset()
{
    engine.reset();
    toneFilter.reset();
    keyboardState.reset();
}

bool MelodyProProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto out = layouts.getMainOutputChannelSet();
    return out == juce::AudioChannelSet::mono() || out == juce::AudioChannelSet::stereo();
}

void MelodyProProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();

    const int numSamples = buffer.getNumSamples();
    const int numChannels = juce::jmin (2, buffer.getNumChannels());
    if (numSamples == 0 || numChannels == 0) return;

    double bpm = 0.0;
    if (auto* head = getPlayHead())
        if (auto position = head->getPosition())
            bpm = position->getBpm().orFallback (0.0);
    hostBpm = bpm;

    midiScratch.clear();
    midiScratch.addEvents (midi, 0, numSamples, 0);
    keyboardState.processNextMidiBuffer (midiScratch, 0, numSamples, true);

    // Ruedas movidas en la interfaz.
    if (const int p = pitchWheel.load(); p != sentPitchWheel)
        midiScratch.addEvent (juce::MidiMessage::pitchWheel (1, p), 0);
    if (const int m = modWheel.load(); m != sentModWheel)
        midiScratch.addEvent (juce::MidiMessage::controllerEvent (1, 1, m), 0);

    // Las ruedas del controlador MIDI se reflejan en la interfaz.
    for (const auto metadata : midi)
    {
        const auto message = metadata.getMessage();
        if (message.isPitchWheel())            pitchWheel = message.getPitchWheelValue();
        else if (message.isControllerOfType (1)) modWheel = message.getControllerValue();
    }
    sentPitchWheel = pitchWheel.load();
    sentModWheel = modWheel.load();

    engine.render (buffer, midiScratch);

    toneFilter.setCutoffFrequency (juce::jmin (toneValue->load(), (float) (getSampleRate() * 0.45)));
    juce::dsp::AudioBlock<float> block (buffer.getArrayOfWritePointers(), (size_t) numChannels, (size_t) numSamples);
    toneFilter.process (juce::dsp::ProcessContextReplacing<float> (block));

    // Panorama de potencia constante, con ganancia unidad en el centro.
    const float gain = juce::Decibels::decibelsToGain (volumeValue->load(), -60.0f);
    const float angle = (panValue->load() + 1.0f) * juce::MathConstants<float>::pi * 0.25f;
    const bool stereo = numChannels == 2;
    leftGain.setTargetValue  (stereo ? gain * std::cos (angle) * juce::MathConstants<float>::sqrt2 : gain);
    rightGain.setTargetValue (stereo ? gain * std::sin (angle) * juce::MathConstants<float>::sqrt2 : gain);

    float peak = 0.0f;
    for (int i = 0; i < numSamples; ++i)
    {
        const float gains[2] { leftGain.getNextValue(), rightGain.getNextValue() };
        for (int ch = 0; ch < numChannels; ++ch)
        {
            float x = buffer.getSample (ch, i) * gains[ch];
            // Protección suave: lineal hasta 0,8 y nunca supera 1,0.
            if (const float a = std::abs (x); a > 0.8f)
                x = std::copysign (0.8f + 0.2f * std::tanh ((a - 0.8f) / 0.2f), x);
            buffer.setSample (ch, i, x);
            peak = juce::jmax (peak, std::abs (x));
        }
    }
    outputPeak = peak;
}

juce::AudioProcessorEditor* MelodyProProcessor::createEditor() { return new MelodyProEditor (*this); }

void MelodyProProcessor::getStateInformation (juce::MemoryBlock& destination)
{
    auto state = parameters.copyState();
    state.setProperty ("editorWidth", editorWidth.load(), nullptr);
    if (auto xml = state.createXml())
        copyXmlToBinary (*xml, destination);
}

void MelodyProProcessor::setStateInformation (const void* data, int size)
{
    if (auto xml = getXmlFromBinary (data, size))
        if (xml->hasTagName (parameters.state.getType()))
        {
            auto state = juce::ValueTree::fromXml (*xml);
            editorWidth = (int) state.getProperty ("editorWidth", 0);
            parameters.replaceState (state);
        }
}
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new melodypro::MelodyProProcessor(); }
