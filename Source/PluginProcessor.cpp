#include "PluginProcessor.h"
#include "PluginEditor.h"

AlternaFXAudioProcessor::AlternaFXAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
    : AudioProcessor(BusesProperties()
#if !JucePlugin_IsMidiEffect
#if !JucePlugin_IsSynth
                         .withInput("Input", juce::AudioChannelSet::stereo(), true)
#endif
                         .withOutput("Output", juce::AudioChannelSet::stereo(), true)
#endif
                         ),
#else
    :
#endif
      apvts(*this, nullptr, "Parameters", createParameterLayout()),
      fxSlot(std::make_unique<PassthroughFX>())
{
}

AlternaFXAudioProcessor::~AlternaFXAudioProcessor()
{
}

juce::AudioProcessorValueTreeState::ParameterLayout AlternaFXAudioProcessor::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "inputTrim",
        "Input Trim",
        juce::NormalisableRange<float>(-12.0f, 12.0f, 0.1f),
        0.0f,
        juce::String(),
        juce::AudioProcessorParameter::genericParameter,
        [](float value, int) { return juce::String(value, 1) + " dB"; }));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "outputTrim",
        "Output Trim",
        juce::NormalisableRange<float>(-12.0f, 12.0f, 0.1f),
        0.0f,
        juce::String(),
        juce::AudioProcessorParameter::genericParameter,
        [](float value, int) { return juce::String(value, 1) + " dB"; }));

    return layout;
}

const juce::String AlternaFXAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool AlternaFXAudioProcessor::acceptsMidi() const
{
#if JucePlugin_WantsMidiInput
    return true;
#else
    return false;
#endif
}

bool AlternaFXAudioProcessor::producesMidi() const
{
#if JucePlugin_ProducesMidiOutput
    return true;
#else
    return false;
#endif
}

bool AlternaFXAudioProcessor::isMidiEffect() const
{
#if JucePlugin_IsMidiEffect
    return true;
#else
    return false;
#endif
}

double AlternaFXAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int AlternaFXAudioProcessor::getNumPrograms()
{
    return 1;
}

int AlternaFXAudioProcessor::getCurrentProgram()
{
    return 0;
}

void AlternaFXAudioProcessor::setCurrentProgram(int index)
{
    juce::ignoreUnused(index);
}

const juce::String AlternaFXAudioProcessor::getProgramName(int index)
{
    juce::ignoreUnused(index);
    return {};
}

void AlternaFXAudioProcessor::changeProgramName(int index, const juce::String& newName)
{
    juce::ignoreUnused(index, newName);
}

void AlternaFXAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    if (fxSlot)
        fxSlot->prepare(sampleRate, samplesPerBlock, getTotalNumInputChannels());
}

void AlternaFXAudioProcessor::releaseResources()
{
    if (fxSlot)
        fxSlot->reset();
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool AlternaFXAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
#if JucePlugin_IsMidiEffect
    juce::ignoreUnused(layouts);
    return true;
#else
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
        && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

#if !JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
#endif

    return true;
#endif
}
#endif

void AlternaFXAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer,
                                            juce::MidiBuffer& midiMessages)
{
    juce::ignoreUnused(midiMessages);
    juce::ScopedNoDenormals noDenormals;

    auto totalNumInputChannels = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear(i, 0, buffer.getNumSamples());

    auto inputTrimDb = apvts.getRawParameterValue("inputTrim")->load();
    auto outputTrimDb = apvts.getRawParameterValue("outputTrim")->load();

    auto inputGain = juce::Decibels::decibelsToGain(inputTrimDb);
    auto outputGain = juce::Decibels::decibelsToGain(outputTrimDb);

    buffer.applyGain(inputGain);

    if (fxSlot)
        fxSlot->process(buffer);

    buffer.applyGain(outputGain);
}

bool AlternaFXAudioProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessorEditor* AlternaFXAudioProcessor::createEditor()
{
    return new AlternaFXAudioProcessorEditor(*this);
}

void AlternaFXAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void AlternaFXAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState(getXmlFromBinary(data, sizeInBytes));

    if (xmlState.get() != nullptr)
        if (xmlState->hasTagName(apvts.state.getType()))
            apvts.replaceState(juce::ValueTree::fromXml(*xmlState));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new AlternaFXAudioProcessor();
}
