#include "PluginProcessor.h"
#include "PluginEditor.h"

AevumProcessor::AevumProcessor()
    : AudioProcessor (BusesProperties()
          .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
          .withOutput ("Output", juce::AudioChannelSet::stereo(), true))
{
}

void AevumProcessor::prepareToPlay (double, int) {}

bool AevumProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo()
        && layouts.getMainInputChannelSet()  == juce::AudioChannelSet::stereo();
}

void AevumProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    // Fase 0: paso directo (la señal pasa sin cambios)
    juce::ignoreUnused (buffer);
}

juce::AudioProcessorEditor* AevumProcessor::createEditor()
{
    return new AevumEditor (*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new AevumProcessor();
}
