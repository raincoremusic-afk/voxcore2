
#include "PluginProcessor.h"
#include "PluginEditor.h"

VoxCoreAudioProcessor::VoxCoreAudioProcessor()
    : AudioProcessor(
        BusesProperties()
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)
    ),
    apvts(
        *this,
        nullptr,
        "VOX_CORE_PARAMETERS",
        createParameterLayout()
    )
{
}

juce::AudioProcessorValueTreeState::ParameterLayout
VoxCoreAudioProcessor::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "threshold",
        "Threshold",
        juce::NormalisableRange<float>(-60.0f, 0.0f, 0.1f),
        -18.0f
    ));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "ratio",
        "Ratio",
        juce::NormalisableRange<float>(1.0f, 20.0f, 0.1f),
        4.0f
    ));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "attack",
        "Attack",
        juce::NormalisableRange<float>(0.1f, 100.0f, 0.1f),
        10.0f
    ));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "release",
        "Release",
        juce::NormalisableRange<float>(10.0f, 1000.0f, 1.0f),
        100.0f
    ));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "makeup",
        "Makeup",
        juce::NormalisableRange<float>(0.0f, 24.0f, 0.1f),
        0.0f
    ));

    layout.add(std::make_unique<juce::AudioParameterBool>(
        "bypass",
        "Bypass",
        false
    ));

    return layout;
}

void VoxCoreAudioProcessor::prepareToPlay(
    double sampleRate,
    int samplesPerBlock)
{
    juce::ignoreUnused(samplesPerBlock);
    juce::ignoreUnused(sampleRate);

    envelope = 0.0f;
}

void VoxCoreAudioProcessor::releaseResources()
{
}

bool VoxCoreAudioProcessor::isBusesLayoutSupported(
    const BusesLayout& layouts) const
{
    const auto input = layouts.getMainInputChannelSet();
    const auto output = layouts.getMainOutputChannelSet();

    if (input != output)
        return false;

    return output == juce::AudioChannelSet::mono()
        || output == juce::AudioChannelSet::stereo();
}

void VoxCoreAudioProcessor::processBlock(
    juce::AudioBuffer<float>& buffer,
    juce::MidiBuffer& midiMessages)
{
    juce::ignoreUnused(midiMessages);

    juce::ScopedNoDenormals noDenormals;

    if (apvts.getRawParameterValue("bypass")->load() > 0.5f)
        return;

    const float threshold =
        apvts.getRawParameterValue("threshold")->load();

    const float ratio =
        apvts.getRawParameterValue("ratio")->load();

    const float attack =
        apvts.getRawParameterValue("attack")->load();

    const float release =
        apvts.getRawParameterValue("release")->load();

    const float makeup =
        apvts.getRawParameterValue("makeup")->load();

    const double sampleRate =
        juce::jmax(1.0, getSampleRate());

    const float attackCoeff = std::exp(
        -1.0f / (0.001f * attack * static_cast<float>(sampleRate))
    );

    const float releaseCoeff = std::exp(
        -1.0f / (0.001f * release * static_cast<float>(sampleRate))
    );

    const float makeupGain =
        juce::Decibels::decibelsToGain(makeup);

    const int numChannels = buffer.getNumChannels();
    const int numSamples = buffer.getNumSamples();

    for (int sample = 0; sample < numSamples; ++sample)
    {
        float detector = 0.0f;

        // Stereo-linked peak detector
        for (int channel = 0; channel < numChannels; ++channel)
        {
            detector = juce::jmax(
                detector,
                std::abs(buffer.getSample(channel, sample))
            );
        }

        const float coefficient =
            detector > envelope ? attackCoeff : releaseCoeff;

        envelope =
            coefficient * envelope
            + (1.0f - coefficient) * detector;

        const float envelopeDb =
            juce::Decibels::gainToDecibels(envelope, -100.0f);

        float gainReductionDb = 0.0f;

        if (envelopeDb > threshold)
        {
            const float compressedDb =
                threshold + (envelopeDb - threshold) / ratio;

            gainReductionDb = compressedDb - envelopeDb;
        }

        const float compressionGain =
            juce::Decibels::decibelsToGain(gainReductionDb);

        const float totalGain =
            compressionGain * makeupGain;

        for (int channel = 0; channel < numChannels; ++channel)
        {
            const float input =
                buffer.getSample(channel, sample);

            buffer.setSample(
                channel,
                sample,
                input * totalGain
            );
        }
    }
}

juce::AudioProcessorEditor*
VoxCoreAudioProcessor::createEditor()
{
    return new VoxCoreAudioProcessorEditor(*this);
}

bool VoxCoreAudioProcessor::hasEditor() const
{
    return true;
}

const juce::String VoxCoreAudioProcessor::getName() const
{
    return "VOX CORE";
}

bool VoxCoreAudioProcessor::acceptsMidi() const
{
    return false;
}

bool VoxCoreAudioProcessor::producesMidi() const
{
    return false;
}

bool VoxCoreAudioProcessor::isMidiEffect() const
{
    return false;
}

double VoxCoreAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int VoxCoreAudioProcessor::getNumPrograms()
{
    return 1;
}

int VoxCoreAudioProcessor::getCurrentProgram()
{
    return 0;
}

void VoxCoreAudioProcessor::setCurrentProgram(int index)
{
    juce::ignoreUnused(index);
}

const juce::String VoxCoreAudioProcessor::getProgramName(int index)
{
    juce::ignoreUnused(index);
    return {};
}

void VoxCoreAudioProcessor::changeProgramName(
    int index,
    const juce::String& newName)
{
    juce::ignoreUnused(index, newName);
}

void VoxCoreAudioProcessor::getStateInformation(
    juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();

    std::unique_ptr<juce::XmlElement> xml(
        state.createXml()
    );

    copyXmlToBinary(*xml, destData);
}

void VoxCoreAudioProcessor::setStateInformation(
    const void* data,
    int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml(
        getXmlFromBinary(data, sizeInBytes)
    );

    if (xml != nullptr
        && xml->hasTagName(apvts.state.getType().toString()))
    {
        apvts.replaceState(
            juce::ValueTree::fromXml(*xml)
        );
    }
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new VoxCoreAudioProcessor();
}
