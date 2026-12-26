#include "Panels.h"

namespace melodypro
{
PendingPanel::PendingPanel (juce::String t, juce::StringArray i, int s)
    : title (std::move (t)), items (std::move (i)), stage (s) {}

void PendingPanel::paint (juce::Graphics& g)
{
    auto area = getLocalBounds().toFloat();
    drawPanel (g, area);
    area = area.reduced (18.0f, 12.0f);

    auto header = area.removeFromTop (30.0f);
    auto badge = header.removeFromRight (84.0f).reduced (0.0f, 3.0f);
    g.setColour (colours::purple.withAlpha (0.18f));
    g.fillRoundedRectangle (badge, 11.0f);
    g.setColour (colours::glow);
    g.setFont (font (14.0f, true));
    g.drawText ("ETAPA " + juce::String (stage), badge, juce::Justification::centred);

    g.setColour (colours::text);
    g.setFont (font (19.0f, true));
    g.drawFittedText (title, header.toNearestInt(), juce::Justification::centredLeft, 1);

    g.setColour (colours::muted);
    g.setFont (font (16.0f));
    const float row = juce::jmin (32.0f, area.getHeight() / (float) juce::jmax (1, items.size()));
    for (const auto& item : items)
        g.drawText (item, area.removeFromTop (row), juce::Justification::centredLeft);
}

void HeroView::paint (juce::Graphics& g)
{
    const auto area = getLocalBounds().toFloat();
    g.setGradientFill ({ juce::Colour (0xff2a1248), area.getCentreX(), area.getY(),
                         colours::background, area.getCentreX(), area.getBottom(), false });
    g.fillRoundedRectangle (area, 14.0f);

    {
        juce::Graphics::ScopedSaveState save (g);
        g.reduceClipRegion (getLocalBounds());
        // Guitarra en coordenadas propias: cuerpo a la izquierda, mástil a la derecha.
        g.addTransform (juce::AffineTransform::scale (0.78f).rotated (-0.24f)
                            .translated (area.getWidth() * 0.19f, area.getHeight() * 0.58f));

        juce::Path body;
        body.startNewSubPath (-170, 0);
        body.cubicTo (-175, -150, -30, -150, 10, -88);
        body.cubicTo (40, -55, 65, -115, 135, -95);
        body.cubicTo (190, -75, 150, -40, 165, 0);
        body.cubicTo (190, 90, 90, 120, 10, 88);
        body.cubicTo (-30, 150, -175, 150, -170, 0);
        body.closeSubPath();

        g.setColour (colours::purple.withAlpha (0.25f));
        g.strokePath (body, juce::PathStrokeType (18.0f));
        g.setGradientFill ({ juce::Colour (0xffc9813b), -40, 0, juce::Colour (0xff4a2108), -40, 150, true });
        g.fillPath (body);
        g.setColour (juce::Colour (0xffe8cfa0));
        g.strokePath (body, juce::PathStrokeType (3.0f));

        g.setColour (juce::Colour (0xff140a06));
        g.fillEllipse (-8, -44, 88, 88);
        g.setColour (juce::Colour (0xffd9a45c));
        g.drawEllipse (-15, -51, 102, 102, 3.0f);

        g.setColour (juce::Colour (0xff24140c));
        g.fillRect (65.0f, -20.0f, 345.0f, 40.0f);                 // mástil
        g.fillRoundedRectangle (405, -29, 90, 58, 10);              // pala
        g.fillRoundedRectangle (-112, -40, 22, 80, 5);              // puente

        g.setColour (juce::Colour (0xff9a958c));
        for (int fret = 0; fret < 14; ++fret)
            g.fillRect (110.0f + fret * 22.0f, -20.0f, 1.5f, 40.0f);
        for (int peg = 0; peg < 3; ++peg)
            for (float side : { -38.0f, 30.0f })
                g.fillEllipse (418.0f + peg * 26.0f, side, 9.0f, 9.0f);
        g.setColour (juce::Colour (0xffe9e4da).withAlpha (0.8f));
        for (int s = 0; s < 6; ++s)
            g.drawLine (-101.0f, -15.0f + s * 6.0f, 450.0f, -15.0f + s * 6.0f, 1.0f);
    }

    auto text = area.withTrimmedLeft (area.getWidth() * 0.60f).reduced (20.0f, 0.0f);
    text = text.withSizeKeepingCentre (text.getWidth(), 150.0f);
    g.setColour (colours::text);
    g.setFont (font (68.0f, true).italicised());
    g.drawFittedText ("MelodyPro", text.removeFromTop (80.0f).toNearestInt(), juce::Justification::centred, 1);
    g.setColour (colours::muted);
    g.setFont (font (19.0f));
    g.drawText ("EL PODER DE LAS " + u ("MELODÍAS"), text.removeFromTop (34.0f), juce::Justification::centred);
    g.setColour (colours::purple);
    g.fillRoundedRectangle (text.removeFromTop (5.0f).reduced (60.0f, 0.0f), 2.5f);
}
}
