// Pruebas sin DAW. Uso opcional: MelodyProTests <carpeta> guarda capturas de la interfaz.
#include <juce_audio_utils/juce_audio_utils.h>
#include <iostream>
#include "Plugin/PluginProcessor.h"
#include "Plugin/PluginEditor.h"

using namespace melodypro;
static int failures = 0;

static void check (bool ok, const char* what)
{
    std::cout << (ok ? "  OK    " : "  FALLO ") << what << std::endl;
    if (! ok) ++failures;
}

struct Result { float peakL = 0, peakR = 0; bool finite = true; };

static Result run (MelodyProProcessor& p, juce::MidiBuffer midi, int blockSize, int blocks)
{
    Result r;
    juce::AudioBuffer<float> buffer (2, blockSize);
    for (int b = 0; b < blocks; ++b)
    {
        p.processBlock (buffer, midi);
        midi.clear();
        for (int ch = 0; ch < 2; ++ch)
            for (int i = 0; i < blockSize; ++i)
                r.finite = r.finite && std::isfinite (buffer.getSample (ch, i));
        r.peakL = juce::jmax (r.peakL, buffer.getMagnitude (0, 0, blockSize));
        r.peakR = juce::jmax (r.peakR, buffer.getMagnitude (1, 0, blockSize));
    }
    return r;
}

static juce::MidiBuffer chord (int notes)
{
    juce::MidiBuffer m;
    for (int i = 0; i < notes; ++i) m.addEvent (juce::MidiMessage::noteOn (1, 40 + i, 1.0f), 0);
    return m;
}

static void set (MelodyProProcessor& p, const char* id, float value)
{
    auto* param = p.parameters.getParameter (id);
    param->setValueNotifyingHost (param->convertTo0to1 (value));
}

int main (int argc, char** argv)
{
    juce::ScopedJuceInitialiser_GUI gui;

    for (double rate : { 44100.0, 48000.0, 96000.0, 192000.0 })
        for (int size : { 1, 32, 512, 4096 })
        {
            MelodyProProcessor p;
            p.setRateAndBufferSizeDetails (rate, size);
            p.prepareToPlay (rate, size);
            const auto r = run (p, chord (4), size, juce::jmax (4, 8192 / size));
            if (! (r.finite && r.peakL > 0.01f && r.peakL <= 1.0f))
                check (false, "audio válido en todas las frecuencias y búferes");
        }
    check (failures == 0, "audio válido: 4 frecuencias x 4 tamaños de búfer");

    MelodyProProcessor p;
    p.setRateAndBufferSizeDetails (48000.0, 256);
    p.prepareToPlay (48000.0, 256);
    check (run (p, {}, 256, 20).peakL < 1.0e-9f, "silencio sin notas");

    set (p, ids::volume, 6.0f);
    const auto loud = run (p, chord (48), 256, 100);
    check (loud.finite && loud.peakL <= 1.0f, "48 notas a +6 dB: sin superar 0 dBFS");

    juce::MidiBuffer off;
    off.addEvent (juce::MidiMessage::allNotesOff (1), 0);
    run (p, off, 256, 200);
    check (run (p, {}, 256, 10).peakL < 1.0e-4f, "note off libera las voces");

    set (p, ids::volume, -6.0f);
    set (p, ids::pan, -1.0f);
    run (p, {}, 256, 10);
    const auto left = run (p, chord (1), 256, 40);
    check (left.peakL > 0.01f && left.peakR < 1.0e-4f, "panorama totalmente a la izquierda");

    p.keyboardState.noteOn (1, 60, 1.0f);
    set (p, ids::pan, 0.0f);
    check (run (p, {}, 256, 20).peakL > 0.01f, "el teclado en pantalla suena");

    juce::MidiBuffer wheels;
    wheels.addEvent (juce::MidiMessage::pitchWheel (1, 12000), 0);
    wheels.addEvent (juce::MidiMessage::controllerEvent (1, 1, 90), 0);
    run (p, wheels, 256, 1);
    check (p.pitchWheel == 12000 && p.modWheel == 90, "Pitch y Mod del controlador MIDI");

    set (p, ids::tone, 900.0f);
    set (p, ids::pan, 0.5f);
    p.editorWidth = 1200;
    juce::MemoryBlock state;
    p.getStateInformation (state);
    MelodyProProcessor restored;
    restored.setStateInformation (state.getData(), (int) state.getSize());
    check (std::abs (restored.parameters.getRawParameterValue (ids::tone)->load() - 900.0f) < 2.0f
           && std::abs (restored.parameters.getRawParameterValue (ids::pan)->load() - 0.5f) < 0.02f
           && restored.editorWidth.load() == 1200, "el proyecto del DAW guarda y restaura el estado");
    restored.setStateInformation ("basura", 6);
    check (true, "datos de estado corruptos no rompen el plugin");

    if (argc > 1)
    {
        const juce::File folder (juce::File::getCurrentWorkingDirectory().getChildFile (argv[1]));
        folder.createDirectory();
        MelodyProProcessor q;
        std::unique_ptr<juce::AudioProcessorEditor> editor (q.createEditor());
        auto* view = static_cast<MelodyProEditor*> (editor.get());
        auto save = [&] (const char* name, int width)
        {
            editor->setSize (width, juce::roundToInt (width * 928.0 / 1648.0));
            const auto image = editor->createComponentSnapshot (editor->getLocalBounds());
            auto file = folder.getChildFile (name);
            file.deleteFile();
            juce::FileOutputStream stream (file);
            check (juce::PNGImageFormat().writeImageToStream (image, stream), name);
        };
        save ("interfaz.png", 1648);
        view->getMainView().showTab (3);
        save ("efectos.png", 1648);
        view->getMainView().showTab (0);
        save ("pequena.png", 824);
    }

    std::cout << (failures == 0 ? "TODAS LAS PRUEBAS PASARON" : "HAY FALLOS") << std::endl;
    return failures == 0 ? 0 : 1;
}
