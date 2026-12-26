#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

namespace melodypro
{
/** Texto UTF-8 (tildes, ñ, ·). */
inline juce::String u (const char* text) { return juce::String::fromUTF8 (text); }

namespace colours
{
    const juce::Colour background { 0xff0b0b0f }, panel { 0xff15151c }, raised { 0xff202029 },
                       border { 0xff33333f }, purple { 0xff8b3dff }, glow { 0xffb57bff },
                       text { 0xfff2f0f7 }, muted { 0xff8d8a9a };
}

juce::Font font (float height, bool bold = false);
void drawPanel (juce::Graphics&, juce::Rectangle<float>, float corner = 14.0f);

class LookAndFeel final : public juce::LookAndFeel_V4
{
public:
    LookAndFeel();
    void drawRotarySlider (juce::Graphics&, int x, int y, int w, int h, float position,
                           float startAngle, float endAngle, juce::Slider&) override;
    void drawButtonBackground (juce::Graphics&, juce::Button&, const juce::Colour&, bool over, bool down) override;
    juce::Font getTextButtonFont (juce::TextButton&, int height) override;
};
}
