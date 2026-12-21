#include "PluginEditor.h"

AevumEditor::AevumEditor (AevumProcessor& p)
    : AudioProcessorEditor (&p), processorRef (p)
{
    setSize (900, 560);
}

void AevumEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff17181b));
    g.setColour (juce::Colour (0xfff0a040));
    g.setFont (juce::FontOptions (28.0f));
    g.drawText ("Kronoson Aevum", getLocalBounds(), juce::Justification::centred);
}
