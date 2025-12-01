#pragma once

#include "FXSlot.h"

class PassthroughFX : public FXSlot
{
public:
    PassthroughFX() = default;
    ~PassthroughFX() override = default;

    void process(juce::AudioBuffer<float>& buffer) override
    {
    }

    void reset() override
    {
    }

    void prepare(double sampleRate, int samplesPerBlock, int numChannels) override
    {
        juce::ignoreUnused(sampleRate, samplesPerBlock, numChannels);
    }
};
