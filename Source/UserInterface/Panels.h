#pragma once
#include "LookAndFeel.h"

namespace melodypro
{
/** Panel reservado para una etapa posterior: se dibuja atenuado y no contiene controles. */
class PendingPanel final : public juce::Component
{
public:
    PendingPanel (juce::String title, juce::StringArray items, int stage);
    void paint (juce::Graphics&) override;

private:
    juce::String title;
    juce::StringArray items;
    int stage;
};

/** Vista central: guitarra dibujada con vectores y nombre del producto. */
class HeroView final : public juce::Component
{
public:
    void paint (juce::Graphics&) override;
};
}
