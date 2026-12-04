
#include "PluginProcessor.h"
#include "PluginEditor.h"

VoxCoreAudioProcessorEditor::VoxCoreAudioProcessorEditor(
    VoxCoreAudioProcessor& processor)
    : AudioProcessorEditor(&processor),
    audioProcessor(processor)
{
    setSize(760, 300);
    setResizable(false, false);

    setupSlider(thresholdSlider, thresholdLabel, "THRESHOLD");
    setupSlider(ratioSlider, ratioLabel, "RATIO");
    setupSlider(attackSlider, attackLabel, "ATTACK");
    setupSlider(releaseSlider, releaseLabel, "RELEASE");
    setupSlider(makeupSlider, makeupLabel, "MAKEUP");

    bypassButton.setColour(
        juce::TextButton::buttonColourId,
        juce::Colour(0xff183c40)
    );

    bypassButton.setColour(
        juce::TextButton::textColourOffId,
        juce::Colour(0xff43e5d0)
    );

    bypassButton.setColour(
        juce::TextButton::buttonOnColourId,
        juce::Colour(0xff43bbaa)
    );

    addAndMakeVisible(bypassButton);

    auto& state = audioProcessor.apvts;

    thresholdAttachment = std::make_unique<SliderAttachment>(
        state, "threshold", thresholdSlider);

    ratioAttachment = std::make_unique<SliderAttachment>(
        state, "ratio", ratioSlider);

    attackAttachment = std::make_unique<SliderAttachment>(
        state, "attack", attackSlider);

    releaseAttachment = std::make_unique<SliderAttachment>(
        state, "release", releaseSlider);

    makeupAttachment = std::make_unique<SliderAttachment>(
        state, "makeup", makeupSlider);

    bypassAttachment = std::make_unique<ButtonAttachment>(
        state, "bypass", bypassButton);
}

void VoxCoreAudioProcessorEditor::setupSlider(
    juce::Slider& slider,
    juce::Label& label,
    const juce::String& text)
{
    addAndMakeVisible(slider);
    addAndMakeVisible(label);

    slider.setSliderStyle(
        juce::Slider::RotaryHorizontalVerticalDrag
    );

    slider.setTextBoxStyle(
        juce::Slider::TextBoxBelow,
        false,
        70,
        22
    );

    slider.setRotaryParameters(
        juce::MathConstants<float>::pi * 1.2f,
        juce::MathConstants<float>::pi * 2.8f,
        true
    );

    slider.setColour(
        juce::Slider::rotarySliderFillColourId,
        juce::Colour(0xff43e5d0)
    );

    slider.setColour(
        juce::Slider::rotarySliderOutlineColourId,
        juce::Colour(0xff303b3d)
    );

    slider.setColour(
        juce::Slider::thumbColourId,
        juce::Colour(0xffd5fff9)
    );

    slider.setColour(
        juce::Slider::textBoxTextColourId,
        juce::Colour(0xffd5fff9)
    );

    slider.setColour(
        juce::Slider::textBoxBackgroundColourId,
        juce::Colour(0xff171e20)
    );

    label.setText(text, juce::dontSendNotification);

    label.setJustificationType(
        juce::Justification::centred
    );

    label.setColour(
        juce::Label::textColourId,
        juce::Colour(0xff43e5d0)
    );

    label.setFont(juce::Font(13.0f, juce::Font::bold));
}

void VoxCoreAudioProcessorEditor::paint(juce::Graphics& g)
{
    const juce::Colour background(0xff101618);
    const juce::Colour panel(0xff171f21);
    const juce::Colour turquoise(0xff43e5d0);

    g.fillAll(background);

    // Main panel
    g.setColour(panel);

    g.fillRoundedRectangle(
        juce::Rectangle<float>(
            14.0f,
            14.0f,
            static_cast<float>(getWidth() - 28),
            static_cast<float>(getHeight() - 28)
        ),
        14.0f
    );

    // Panel border
    g.setColour(turquoise.withAlpha(0.35f));

    g.drawRoundedRectangle(
        juce::Rectangle<float>(
            14.0f,
            14.0f,
            static_cast<float>(getWidth() - 28),
            static_cast<float>(getHeight() - 28)
        ),
        14.0f,
        1.5f
    );

    // Logo
    g.setColour(turquoise);
    g.setFont(juce::Font(25.0f, juce::Font::bold));

    g.drawText(
        "VOX CORE",
        32,
        27,
        250,
        36,
        juce::Justification::centredLeft
    );

    // Subtitle
    g.setColour(juce::Colour(0xff83999a));
    g.setFont(juce::Font(10.0f));

    g.drawText(
        "VOCAL PROCESSOR  /  FET COMPRESSOR",
        34,
        62,
        350,
        18,
        juce::Justification::centredLeft
    );

    // Accent line
    g.setColour(turquoise.withAlpha(0.6f));

    g.fillRoundedRectangle(
        32.0f,
        85.0f,
        696.0f,
        1.5f,
        1.0f
    );
}

void VoxCoreAudioProcessorEditor::resized()
{
    const int margin = 30;
    const int gap = 18;

    const int controlWidth =
        (getWidth() - margin * 2 - gap * 4) / 5;

    const int labelY = 103;
    const int sliderY = 124;

    juce::Slider* sliders[] =
    {
        &thresholdSlider,
        &ratioSlider,
        &attackSlider,
        &releaseSlider,
        &makeupSlider
    };

    juce::Label* labels[] =
    {
        &thresholdLabel,
        &ratioLabel,
        &attackLabel,
        &releaseLabel,
        &makeupLabel
    };

    for (int i = 0; i < 5; ++i)
    {
        const int x = margin + i * (controlWidth + gap);

        labels[i]->setBounds(
            x,
            labelY,
            controlWidth,
            24
        );

        sliders[i]->setBounds(
            x,
            sliderY,
            controlWidth,
            145
        );
    }

    bypassButton.setBounds(
        getWidth() - 145,
        32,
        110,
        34
    );
}
