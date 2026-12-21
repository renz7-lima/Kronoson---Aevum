#pragma once
#include <juce_audio_processors/juce_audio_processors.h>

namespace ParamIDs
{
    // Space
    inline constexpr const char* mode      = "mode";
    inline constexpr const char* size      = "size";
    inline constexpr const char* decay     = "decay";
    inline constexpr const char* predelay  = "predelay";
    inline constexpr const char* diffusion = "diffusion";
    inline constexpr const char* density   = "density";
    inline constexpr const char* earlyLate = "earlyLate";
    inline constexpr const char* freeze    = "freeze";
    // Tone
    inline constexpr const char* lowDecay  = "lowDecay";
    inline constexpr const char* highDecay = "highDecay";
    inline constexpr const char* lowXover  = "lowXover";
    inline constexpr const char* highXover = "highXover";
    inline constexpr const char* damping   = "damping";
    inline constexpr const char* slope     = "slope";
    inline constexpr const char* bassCut   = "bassCut";
    inline constexpr const char* tilt      = "tilt";
    // Modulation
    inline constexpr const char* modRate   = "modRate";
    inline constexpr const char* modDepth  = "modDepth";
    inline constexpr const char* modRandom = "modRandom";
    // Character
    inline constexpr const char* driveType = "driveType";
    inline constexpr const char* drive     = "drive";
    inline constexpr const char* bias      = "bias";
    inline constexpr const char* age       = "age";
    inline constexpr const char* noise     = "noise";
    inline constexpr const char* wowFlutter = "wowFlutter";
    inline constexpr const char* bandwidth = "bandwidth";
    inline constexpr const char* satPos    = "satPos";
    // Shimmer
    inline constexpr const char* shimPitch = "shimPitch";
    inline constexpr const char* shimFb    = "shimFb";
    inline constexpr const char* shimMix   = "shimMix";
    // Ducking
    inline constexpr const char* duckAmount  = "duckAmount";
    inline constexpr const char* duckAttack  = "duckAttack";
    inline constexpr const char* duckRelease = "duckRelease";
    // Output
    inline constexpr const char* width     = "width";
    inline constexpr const char* monoBass  = "monoBass";
    inline constexpr const char* mixMode   = "mixMode";
    inline constexpr const char* mix       = "mix";
    inline constexpr const char* output    = "output";
    // Global
    inline constexpr const char* morph     = "morph";
    inline constexpr const char* oversampling = "oversampling";
    inline constexpr const char* bypass    = "bypass";
    // Mod matrix: modSrc1..4, modDst1..4, modAmt1..4 (se generan en Parameters.cpp)
}

namespace Params
{
    juce::AudioProcessorValueTreeState::ParameterLayout createLayout();
}
