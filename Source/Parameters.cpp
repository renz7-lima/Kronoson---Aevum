#include "Parameters.h"

namespace
{
    using Layout = juce::AudioProcessorValueTreeState::ParameterLayout;
    using Range  = juce::NormalisableRange<float>;

    void addFloat (Layout& l, const char* id, const juce::String& name,
                   float lo, float hi, float def,
                   float step = 0.01f, float skew = 1.0f,
                   const juce::String& unit = {})
    {
        l.add (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { id, 1 }, name,
            Range (lo, hi, step, skew), def,
            juce::AudioParameterFloatAttributes().withLabel (unit)));
    }

    void addChoice (Layout& l, const char* id, const juce::String& name,
                    const juce::StringArray& items, int def)
    {
        l.add (std::make_unique<juce::AudioParameterChoice> (
            juce::ParameterID { id, 1 }, name, items, def));
    }

    void addBool (Layout& l, const juce::String& id, const juce::String& name, bool def)
    {
        l.add (std::make_unique<juce::AudioParameterBool> (
            juce::ParameterID { id, 1 }, name, def));
    }
}

juce::AudioProcessorValueTreeState::ParameterLayout Params::createLayout()
{
    using namespace ParamIDs;
    Layout l;

    // Space
    addChoice (l, mode, "Mode",
               { "Plate", "Hall", "Room", "Chamber", "Spring", "Shimmer", "Cloud" }, 1);
    addFloat (l, size,      "Size",       0.0f, 100.0f, 55.0f, 0.1f, 1.0f, "%");
    addFloat (l, decay,     "Decay",      0.1f, 60.0f,  2.4f,  0.01f, 0.35f, "s");
    addFloat (l, predelay,  "Pre-delay",  0.0f, 500.0f, 28.0f, 0.1f, 0.5f, "ms");
    addFloat (l, diffusion, "Diffusion",  0.0f, 100.0f, 70.0f, 0.1f, 1.0f, "%");
    addFloat (l, density,   "Density",    0.0f, 100.0f, 70.0f, 0.1f, 1.0f, "%");
    addFloat (l, earlyLate, "Early/Late", 0.0f, 100.0f, 40.0f, 0.1f, 1.0f, "%");
    addBool  (l, freeze,    "Freeze", false);

    // Tone
    addFloat (l, lowDecay,  "Low Decay",  0.1f, 4.0f, 1.4f, 0.01f, 0.6f, "x");
    addFloat (l, highDecay, "High Decay", 0.1f, 4.0f, 0.6f, 0.01f, 0.6f, "x");
    addFloat (l, lowXover,  "Low Crossover",  50.0f, 1000.0f, 260.0f, 1.0f, 0.4f, "Hz");
    addFloat (l, highXover, "High Crossover", 1000.0f, 12000.0f, 4200.0f, 1.0f, 0.4f, "Hz");
    addFloat (l, damping,   "Damping",    1000.0f, 20000.0f, 6800.0f, 1.0f, 0.4f, "Hz");
    addChoice (l, slope,    "Slope", { "6 dB/oct", "12 dB/oct", "24 dB/oct" }, 1);
    addFloat (l, bassCut,   "Bass Cut",   20.0f, 500.0f, 80.0f, 1.0f, 0.4f, "Hz");
    addFloat (l, tilt,      "Tilt EQ",    -6.0f, 6.0f, 1.2f, 0.01f, 1.0f, "dB");

    // Modulation
    addFloat (l, modRate,   "Mod Rate",   0.01f, 10.0f, 0.5f, 0.01f, 0.4f, "Hz");
    addFloat (l, modDepth,  "Mod Depth",  0.0f, 100.0f, 30.0f, 0.1f, 1.0f, "%");
    addFloat (l, modRandom, "Mod Random", 0.0f, 100.0f, 20.0f, 0.1f, 1.0f, "%");

    // Character
    addChoice (l, driveType, "Drive Type", { "Tape", "Tube", "Transformer" }, 0);
    addFloat (l, drive,     "Drive",      0.0f, 10.0f, 4.0f, 0.01f);
    addFloat (l, bias,      "Bias",       -100.0f, 100.0f, 0.0f, 0.1f, 1.0f, "%");
    addFloat (l, age,       "Age",        0.0f, 100.0f, 30.0f, 0.1f, 1.0f, "%");
    addFloat (l, noise,     "Noise",      -90.0f, -30.0f, -62.0f, 0.1f, 1.0f, "dB");
    addFloat (l, wowFlutter,"Wow/Flutter",0.0f, 2.0f, 0.2f, 0.01f, 1.0f, "%");
    addChoice (l, bandwidth,"Bandwidth", { "Off", "16 bit", "12 bit" }, 1);
    addChoice (l, satPos,   "Saturation Position", { "Pre", "In-loop", "Post" }, 1);

    // Shimmer
    addChoice (l, shimPitch,"Shimmer Pitch", { "-24", "-12", "+12", "+24" }, 2);
    addFloat (l, shimFb,    "Shimmer Feedback", 0.0f, 100.0f, 40.0f, 0.1f, 1.0f, "%");
    addFloat (l, shimMix,   "Shimmer Mix",      0.0f, 100.0f, 0.0f, 0.1f, 1.0f, "%");

    // Ducking
    addFloat (l, duckAmount,  "Duck Amount",  0.0f, 100.0f, 0.0f, 0.1f, 1.0f, "%");
    addFloat (l, duckAttack,  "Duck Attack",  1.0f, 200.0f, 10.0f, 0.1f, 0.5f, "ms");
    addFloat (l, duckRelease, "Duck Release", 10.0f, 2000.0f, 300.0f, 1.0f, 0.5f, "ms");

    // Output
    addFloat (l, width,    "Width",   0.0f, 200.0f, 120.0f, 0.1f, 1.0f, "%");
    addBool  (l, monoBass, "Mono Bass", true);
    addChoice (l, mixMode, "Mix Mode", { "Insert", "Send" }, 0);
    addFloat (l, mix,      "Mix",     0.0f, 100.0f, 40.0f, 0.1f, 1.0f, "%");
    addFloat (l, output,   "Output",  -24.0f, 12.0f, -1.0f, 0.1f, 1.0f, "dB");

    // Global
    addFloat (l, morph, "Morph", 0.0f, 1.0f, 0.0f, 0.001f);
    addChoice (l, oversampling, "Oversampling", { "Off", "2x", "4x" }, 1);
    addBool  (l, bypass, "Bypass", false);

    // Mod matrix (4 slots)
    const juce::StringArray sources { "None", "LFO 1", "LFO 2", "Envelope", "Input follower", "Mod wheel" };
    const juce::StringArray dests   { "None", "Decay", "Size", "Mix", "Damping", "Drive",
                                      "Width", "Pre-delay", "Shimmer fb" };
    for (int i = 1; i <= 4; ++i)
    {
        const auto n = juce::String (i);
        l.add (std::make_unique<juce::AudioParameterChoice> (
            juce::ParameterID { "modSrc" + n, 1 }, "Mod Source " + n, sources, 0));
        l.add (std::make_unique<juce::AudioParameterChoice> (
            juce::ParameterID { "modDst" + n, 1 }, "Mod Dest " + n, dests, 0));
        l.add (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { "modAmt" + n, 1 }, "Mod Amount " + n,
            Range (-100.0f, 100.0f, 0.1f), 0.0f));
    }

    return l;
}
