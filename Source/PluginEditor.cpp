#include "PluginProcessor.h"
#include "PluginEditor.h"

AlternaFXAudioProcessorEditor::AlternaFXAudioProcessorEditor(AlternaFXAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    setSize(400, 300);
}

AlternaFXAudioProcessorEditor::~AlternaFXAudioProcessorEditor()
{
}

void AlternaFXAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(getLookAndFeel().findColour(juce::ResizableWindow::backgroundColourId));

    g.setColour(juce::Colours::white);
    g.setFont(15.0f);
    g.drawFittedText("AlternaFX", getLocalBounds(), juce::Justification::centred, 1);
}

void AlternaFXAudioProcessorEditor::resized()
{
}
