#pragma once

#include <JuceHeader.h>

class FXSlot
{
public:
    virtual ~FXSlot() = default;

    virtual void process(juce::AudioBuffer<float>& buffer) = 0;

    virtual void reset() = 0;

    virtual void prepare(double sampleRate, int samplesPerBlock, int numChannels) = 0;
};
