#include "LookAndFeel.h"

namespace melodypro
{
juce::Font font (float height, bool bold)
{
    return juce::Font (juce::FontOptions (height, bold ? juce::Font::bold : juce::Font::plain));
}

void drawPanel (juce::Graphics& g, juce::Rectangle<float> area, float corner)
{
    g.setGradientFill ({ colours::raised.withAlpha (0.95f), area.getX(), area.getY(),
                         colours::panel, area.getX(), area.getBottom(), false });
    g.fillRoundedRectangle (area, corner);
    g.setColour (colours::border);
    g.drawRoundedRectangle (area.reduced (0.5f), corner, 1.0f);
}

LookAndFeel::LookAndFeel()
{
    setColour (juce::TextButton::textColourOffId, colours::text);
    setColour (juce::TextButton::textColourOnId, juce::Colours::white);
    setColour (juce::TooltipWindow::backgroundColourId, colours::raised);
    setColour (juce::TooltipWindow::textColourId, colours::text);
}

void LookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int w, int h, float position,
                                    float startAngle, float endAngle, juce::Slider& slider)
{
    const auto area = juce::Rectangle<int> (x, y, w, h).toFloat().reduced (6.0f);
    const float radius = juce::jmin (area.getWidth(), area.getHeight()) * 0.5f;
    const auto centre = area.getCentre();
    const float angle = startAngle + position * (endAngle - startAngle);
    const bool enabled = slider.isEnabled();

    auto arc = [&] (float to, juce::Colour colour, float thickness)
    {
        juce::Path p;
        p.addCentredArc (centre.x, centre.y, radius, radius, 0.0f, startAngle, to, true);
        g.setColour (colour);
        g.strokePath (p, juce::PathStrokeType (thickness, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    };

    arc (endAngle, colours::border, 4.0f);
    if (enabled)
    {
        arc (angle, colours::purple.withAlpha (0.3f), 10.0f);
        arc (angle, colours::glow, 4.0f);
    }

    const float inner = radius - 9.0f;
    g.setGradientFill ({ juce::Colour (0xff3a3a46), centre.x, centre.y - inner,
                         juce::Colour (0xff101015), centre.x, centre.y + inner, false });
    g.fillEllipse (centre.x - inner, centre.y - inner, inner * 2, inner * 2);

    g.setColour (enabled ? colours::text : colours::muted);
    g.drawLine ({ centre.getPointOnCircumference (inner * 0.45f, angle),
                  centre.getPointOnCircumference (inner * 0.85f, angle) }, 3.0f);
}

void LookAndFeel::drawButtonBackground (juce::Graphics& g, juce::Button& button, const juce::Colour&,
                                        bool over, bool down)
{
    const auto area = button.getLocalBounds().toFloat().reduced (3.0f);
    const bool on = button.getToggleState();

    if (on)
    {
        g.setColour (colours::purple.withAlpha (0.35f));
        g.fillRoundedRectangle (area.expanded (3.0f), 12.0f);
    }
    g.setColour (on ? colours::purple.darker (0.6f) : colours::raised.brighter (over || down ? 0.12f : 0.0f));
    g.fillRoundedRectangle (area, 9.0f);
    g.setColour (on ? colours::glow : colours::border);
    g.drawRoundedRectangle (area, 9.0f, on ? 1.6f : 1.0f);
}

juce::Font LookAndFeel::getTextButtonFont (juce::TextButton&, int height)
{
    return font (juce::jmin (18.0f, (float) height * 0.42f));
}
}
