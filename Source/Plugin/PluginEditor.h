#pragma once
#include "PluginProcessor.h"
#include "UserInterface/LookAndFeel.h"
#include "UserInterface/Panels.h"

namespace melodypro
{
/** Lienzo de diseño de 1648 x 928; el editor lo escala de forma uniforme. */
class MainView final : public juce::Component, private juce::Timer
{
public:
    static constexpr int designWidth = 1648, designHeight = 928, numTabs = 6;

    explicit MainView (MelodyProProcessor&);
    void paint (juce::Graphics&) override;
    void resized() override;
    void showTab (int index);

private:
    struct Knob
    {
        juce::Slider slider { juce::Slider::RotaryHorizontalVerticalDrag, juce::Slider::NoTextBox };
        juce::Label name, value;
        std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attachment;
    };

    void timerCallback() override;
    void setupKnob (Knob&, const char* paramId, const juce::String& title);
    void setupWheel (juce::Slider&, double min, double max, double value);

    MelodyProProcessor& processor;
    std::array<juce::TextButton, numTabs> tabs;
    int currentTab = 0;

    PendingPanel instruments, library, chords, generator, featured;
    HeroView hero;
    std::unique_ptr<PendingPanel> tabPage;

    Knob tone, volume, pan;
    juce::Slider pitch { juce::Slider::LinearVertical, juce::Slider::NoTextBox },
                 mod   { juce::Slider::LinearVertical, juce::Slider::NoTextBox };
    juce::MidiKeyboardComponent keyboard;
    float meter = 0.0f;
};

class MelodyProEditor final : public juce::AudioProcessorEditor
{
public:
    explicit MelodyProEditor (MelodyProProcessor&);
    ~MelodyProEditor() override;
    void paint (juce::Graphics& g) override { g.fillAll (colours::background); }
    void resized() override;

    MainView& getMainView() { return *view; }

private:
    MelodyProProcessor& processor;
    LookAndFeel lookAndFeel;
    std::unique_ptr<MainView> view;
};
}
