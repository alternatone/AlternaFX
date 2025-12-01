#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

class AlternaFXAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    AlternaFXAudioProcessorEditor(AlternaFXAudioProcessor&);
    ~AlternaFXAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    AlternaFXAudioProcessor& audioProcessor;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AlternaFXAudioProcessorEditor)
};
