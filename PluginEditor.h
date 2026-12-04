
#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

class VoxCoreAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit VoxCoreAudioProcessorEditor(
        VoxCoreAudioProcessor& processor
    );

    ~VoxCoreAudioProcessorEditor() override = default;

    void paint(juce::Graphics& g) override;
    void resized() override;

private:
    VoxCoreAudioProcessor& audioProcessor;

    juce::Slider thresholdSlider;
    juce::Slider ratioSlider;
    juce::Slider attackSlider;
    juce::Slider releaseSlider;
    juce::Slider makeupSlider;

    juce::Label thresholdLabel;
    juce::Label ratioLabel;
    juce::Label attackLabel;
    juce::Label releaseLabel;
    juce::Label makeupLabel;

    juce::TextButton bypassButton{ "BYPASS" };

    using SliderAttachment =
        juce::AudioProcessorValueTreeState::SliderAttachment;

    using ButtonAttachment =
        juce::AudioProcessorValueTreeState::ButtonAttachment;

    std::unique_ptr<SliderAttachment> thresholdAttachment;
    std::unique_ptr<SliderAttachment> ratioAttachment;
    std::unique_ptr<SliderAttachment> attackAttachment;
    std::unique_ptr<SliderAttachment> releaseAttachment;
    std::unique_ptr<SliderAttachment> makeupAttachment;

    std::unique_ptr<ButtonAttachment> bypassAttachment;

    void setupSlider(
        juce::Slider& slider,
        juce::Label& label,
        const juce::String& text
    );

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(
        VoxCoreAudioProcessorEditor
    )
};
