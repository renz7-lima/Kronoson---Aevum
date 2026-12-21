#pragma once
#include "PluginProcessor.h"

class AevumEditor : public juce::AudioProcessorEditor
{
public:
    explicit AevumEditor (AevumProcessor&);
    ~AevumEditor() override = default;

    void paint (juce::Graphics&) override;
    void resized() override {}

private:
    AevumProcessor& processorRef;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AevumEditor)
};
