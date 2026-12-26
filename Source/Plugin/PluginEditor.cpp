#include "PluginEditor.h"

namespace melodypro
{
namespace
{
const char* const tabNames[] { "Instrumentos", "Melodías", "Composición", "Efectos", "Mezcla", "Configuración" };

std::unique_ptr<PendingPanel> makeTabPage (int tab)
{
    auto page = [] (const char* title, std::initializer_list<const char*> lines, int stage)
    {
        juce::StringArray items;
        for (auto* line : lines) items.add (u (line));
        return std::make_unique<PendingPanel> (u (title), items, stage);
    };

    switch (tab)
    {
        case 1:  return page ("Melodías", { "Biblioteca de patrones originales de champeta urbana",
                                            "Escuchar, seleccionar y exportar a MIDI" }, 6);
        case 2:  return page ("Composición", { "Generador de melodías (Etapa 5)",
                                               "Editor piano roll con deshacer y rehacer" }, 7);
        case 3:  return page ("Efectos", { "Reverb, delay, chorus, EQ, compresor",
                                           "Saturación, distorsión, amplificador y amplitud estéreo" }, 8);
        case 4:  return page ("Mezcla", { "Niveles y balance de los efectos" }, 8);
        default: return page ("Configuración", { "Rutas de bibliotecas de muestras y preferencias" }, 4);
    }
}
}

MainView::MainView (MelodyProProcessor& p)
    : processor (p),
      instruments (u ("INSTRUMENTOS"),
                   { u ("Electroacústica"), u ("Eléctrica"), u ("Acústica"), u ("Clásica"), "Nylon", "Tropical",
                     "Champetera", "Funk", "Rock", "Jazz", "Salsa", "Urbana", "",
                     "Rasgueo / Punteo / Arpegio", "Acordes / Fingerpicking", "Palm mute / Legato" }, 3),
      library (u ("Biblioteca de Sonidos"),
               { "Buscador", u ("Categorías"), "Instrumentos", "Presets", "Favoritos", "Vista previa" }, 4),
      chords ("Motor de Acordes", { "Tonalidad y escala", u ("Progresiones armónicas"), "Tempo sincronizado" }, 5),
      generator (u ("Generador de Melodías"), { "Champeta urbana", u ("Variaciones y exportación") }, 5),
      featured (u ("Melodías Destacadas"),
                { u ("Ritmo Costeño  ·  Punteo Urbano  ·  Melodía Champeta  ·  Intro Ganadora"),
                  u ("Respuesta Perfecta  ·  Champeta Flow  ·  Guitarra Tropical  ·  Melodía Pegajosa") }, 6),
      keyboard (p.keyboardState, juce::MidiKeyboardComponent::horizontalKeyboard)
{
    for (int i = 0; i < numTabs; ++i)
    {
        auto& tab = tabs[(size_t) i];
        tab.setButtonText (u (tabNames[i]));
        tab.setRadioGroupId (1);
        tab.setClickingTogglesState (true);
        tab.onClick = [this, i] { if (tabs[(size_t) i].getToggleState()) showTab (i); };
        addAndMakeVisible (tab);
    }

    for (auto* c : std::initializer_list<juce::Component*> { &instruments, &library, &chords, &generator, &featured, &hero, &keyboard })
        addAndMakeVisible (c);

    setupKnob (tone, ids::tone, "Tono");
    setupKnob (volume, ids::volume, "Volumen");
    setupKnob (pan, ids::pan, "Panorama");

    setupWheel (pitch, 0, 16383, processor.pitchWheel.load());
    pitch.onValueChange = [this] { processor.pitchWheel = (int) pitch.getValue(); };
    pitch.onDragEnd     = [this] { pitch.setValue (8192); };   // vuelve al centro, como una rueda física
    setupWheel (mod, 0, 127, processor.modWheel.load());
    mod.onValueChange = [this] { processor.modWheel = (int) mod.getValue(); };

    keyboard.setAvailableRange (36, 96);                       // notas MIDI 36 a 96 (cinco octavas)
    keyboard.setScrollButtonsVisible (false);
    keyboard.setColour (juce::MidiKeyboardComponent::keyDownOverlayColourId, colours::purple);
    keyboard.setColour (juce::MidiKeyboardComponent::mouseOverKeyOverlayColourId, colours::purple.withAlpha (0.35f));

    setSize (designWidth, designHeight);
    tabs[0].setToggleState (true, juce::dontSendNotification);
    startTimerHz (30);
}

void MainView::setupKnob (Knob& knob, const char* paramId, const juce::String& title)
{
    addAndMakeVisible (knob.slider);
    for (auto* label : { &knob.name, &knob.value })
    {
        label->setJustificationType (juce::Justification::centred);
        label->setColour (juce::Label::textColourId, colours::text);
        label->setFont (font (17.0f, label == &knob.value));
        addAndMakeVisible (label);
    }
    knob.name.setText (title, juce::dontSendNotification);

    knob.attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        processor.parameters, paramId, knob.slider);
    const juce::String id (paramId);
    knob.slider.onValueChange = [&knob, id]
    {
        const auto v = knob.slider.getValue();
        juce::String s;
        if (id == ids::volume)  s = juce::String (v, 1) + " dB";
        else if (id == ids::tone) s = v >= 1000 ? juce::String (v / 1000.0, 1) + " kHz" : juce::String ((int) v) + " Hz";
        else if (std::abs (v) < 0.005) s = "Centro";
        else s = juce::String ((int) std::round (std::abs (v) * 100)) + (v < 0 ? " % Izq" : " % Der");
        knob.value.setText (s, juce::dontSendNotification);
    };
    knob.slider.onValueChange();
    knob.slider.setDoubleClickReturnValue (true, id == ids::volume ? -6.0 : id == ids::pan ? 0.0 : 12000.0);
}

void MainView::setupWheel (juce::Slider& wheel, double min, double max, double value)
{
    wheel.setRange (min, max, 1.0);
    wheel.setValue (value, juce::dontSendNotification);
    wheel.setColour (juce::Slider::backgroundColourId, colours::raised);
    wheel.setColour (juce::Slider::trackColourId, colours::purple);
    wheel.setColour (juce::Slider::thumbColourId, colours::glow);
    addAndMakeVisible (wheel);
}

void MainView::showTab (int index)
{
    currentTab = juce::jlimit (0, numTabs - 1, index);
    tabs[(size_t) currentTab].setToggleState (true, juce::dontSendNotification);

    const bool home = currentTab == 0;
    for (auto* c : std::initializer_list<juce::Component*> { &instruments, &library, &featured, &hero })
        c->setVisible (home);

    tabPage.reset();
    if (! home)
    {
        tabPage = makeTabPage (currentTab);
        addAndMakeVisible (*tabPage);
        tabPage->setBounds (14, 140, 1620, 526);
    }
}

void MainView::resized()
{
    for (int i = 0; i < numTabs; ++i)
        tabs[(size_t) i].setBounds (548 + i * 152, 48, 146, 70);

    instruments.setBounds (14, 140, 300, 526);
    hero.setBounds (326, 140, 956, 362);
    featured.setBounds (326, 514, 956, 152);
    library.setBounds (1294, 140, 340, 526);
    chords.setBounds (14, 678, 360, 128);
    generator.setBounds (1294, 678, 340, 128);

    int x = 500;
    for (auto* knob : { &tone, &volume, &pan })
    {
        knob->slider.setBounds (x, 678, 130, 84);
        knob->name.setBounds (x, 760, 130, 22);
        knob->value.setBounds (x, 782, 130, 22);
        x += 259;
    }

    pitch.setBounds (30, 822, 44, 76);
    mod.setBounds (92, 822, 44, 76);
    keyboard.setBounds (160, 818, 1474, 102);
    keyboard.setKeyWidth (1474.0f / 36.0f);                    // 36 teclas blancas entre las notas 36 y 96
}

void MainView::paint (juce::Graphics& g)
{
    g.fillAll (colours::background);

    g.setColour (colours::muted);
    g.setFont (font (15.0f));
    g.drawText (u ("v0.1.0 · Etapa 1 · SONIDO DE PRUEBA (todavía no es una guitarra)"),
                16, 8, 800, 24, juce::Justification::centredLeft);
    const auto bpm = processor.hostBpm.load();
    g.drawText (bpm > 0 ? "Tempo del DAW: " + juce::String (bpm, 1) + " BPM" : juce::String ("Sin tempo del DAW"),
                1200, 8, 432, 24, juce::Justification::centredRight);

    drawPanel (g, { 14, 36, 520, 92 });
    g.setColour (colours::text);
    g.setFont (font (52.0f, true).italicised());
    g.drawText ("MelodyPro", 14, 40, 520, 56, juce::Justification::centred);
    g.setColour (colours::glow);
    g.setFont (font (16.0f));
    g.drawText (u ("CREA · TOCA · PRODUCE"), 14, 96, 520, 24, juce::Justification::centred);

    // Medidor de salida (pico real, de -48 a 0 dB).
    const float db = juce::Decibels::gainToDecibels (meter, -48.0f);
    for (int i = 0; i < 16; ++i)
    {
        g.setColour (-48.0f + i * 3.0f < db ? (i > 13 ? juce::Colours::orangered : juce::Colour (0xff3ddc84))
                                            : colours::raised);
        g.fillRect (1478 + i * 10, 68, 6, 30);
    }

    drawPanel (g, { 386, 674, 896, 136 }, 60.0f);
    g.setColour (colours::muted);
    g.setFont (font (16.0f));
    g.drawText ("Pitch", 22, 900, 60, 22, juce::Justification::centred);
    g.drawText ("Mod", 84, 900, 60, 22, juce::Justification::centred);
}

void MainView::timerCallback()
{
    meter = juce::jmax (processor.outputPeak.load(), meter * 0.82f);
    repaint (1470, 60, 170, 46);
    repaint (1200, 8, 432, 24);

    if (! pitch.isMouseButtonDown()) pitch.setValue (processor.pitchWheel.load(), juce::dontSendNotification);
    if (! mod.isMouseButtonDown())   mod.setValue (processor.modWheel.load(), juce::dontSendNotification);
}

MelodyProEditor::MelodyProEditor (MelodyProProcessor& p)
    : AudioProcessorEditor (p), processor (p)
{
    setLookAndFeel (&lookAndFeel);
    view = std::make_unique<MainView> (p);
    addAndMakeVisible (*view);

    int width = processor.editorWidth.load();
    if (width <= 0)
    {
        width = MainView::designWidth;
        if (auto* display = juce::Desktop::getInstance().getDisplays().getPrimaryDisplay())
            width = juce::jmin (width, (int) (display->userBounds.getWidth() * 0.85));
    }
    width = juce::jlimit (824, 2472, width);

    setResizable (true, true);
    setResizeLimits (824, 464, 2472, 1392);
    getConstrainer()->setFixedAspectRatio ((double) MainView::designWidth / MainView::designHeight);
    setSize (width, juce::roundToInt (width * (double) MainView::designHeight / MainView::designWidth));
}

MelodyProEditor::~MelodyProEditor()
{
    // Si la interfaz se cierra con la rueda desplazada, el tono no debe quedar desafinado.
    processor.pitchWheel = 8192;
    view.reset();
    setLookAndFeel (nullptr);
}

void MelodyProEditor::resized()
{
    if (view == nullptr) return;
    const float scale = juce::jmin ((float) getWidth() / MainView::designWidth,
                                    (float) getHeight() / MainView::designHeight);
    view->setTransform (juce::AffineTransform::scale (scale));
    processor.editorWidth = getWidth();
}
}
