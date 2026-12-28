#include "PluginEditor.h"

namespace
{
    const juce::Colour bgTop    (0xff15101f);
    const juce::Colour bgBottom (0xff241a3a);
    const juce::Colour accent   (0xffa78bfa);
    const juce::Colour textCol  (0xffe9e3ff);
    const juce::Colour trackCol (0xff3a2f55);

    struct KnobDef
    {
        const char* paramId;
        const char* caption;
    };

    constexpr std::array<KnobDef, 6> knobDefs { {
        { "slice",   "SLICE" },
        { "repeats", "REPEATS" },
        { "chance",  "CHANCE" },
        { "pitch",   "PITCH" },
        { "mix",     "MIX" },
        { "output",  "OUTPUT" },
    } };
}

NyokiEditor::NyokiEditor (NyokiProcessor& p)
    : AudioProcessorEditor (&p), processor (p)
{
    setSize (560, 340);

    titleLabel.setText ("NYOKI", juce::dontSendNotification);
    titleLabel.setFont (juce::Font (26.0f, juce::Font::bold));
    titleLabel.setColour (juce::Label::textColourId, accent);
    addAndMakeVisible (titleLabel);

    reverseButton.setColour (juce::ToggleButton::textColourId, textCol);
    reverseButton.setColour (juce::ToggleButton::tickColourId, accent);
    reverseButton.setColour (juce::ToggleButton::tickDisabledColourId, trackCol);
    addAndMakeVisible (reverseButton);

    reverseAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (
        processor.apvts, "reverse", reverseButton);

    for (size_t i = 0; i < knobs.size(); ++i)
    {
        auto& k = knobs[i];

        k.slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        k.slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 70, 18);
        k.slider.setColour (juce::Slider::rotarySliderFillColourId, accent);
        k.slider.setColour (juce::Slider::rotarySliderOutlineColourId, trackCol);
        k.slider.setColour (juce::Slider::thumbColourId, textCol);
        k.slider.setColour (juce::Slider::textBoxTextColourId, textCol);
        k.slider.setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
        addAndMakeVisible (k.slider);

        k.label.setText (knobDefs[i].caption, juce::dontSendNotification);
        k.label.setJustificationType (juce::Justification::centred);
        k.label.setColour (juce::Label::textColourId, textCol.withAlpha (0.7f));
        addAndMakeVisible (k.label);

        k.attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
            processor.apvts, knobDefs[i].paramId, k.slider);
    }
}

void NyokiEditor::paint (juce::Graphics& g)
{
    juce::ColourGradient grad (bgTop, 0.0f, 0.0f, bgBottom, 0.0f, (float) getHeight(), false);
    g.setGradientFill (grad);
    g.fillAll();

    g.setColour (accent.withAlpha (0.25f));
    g.drawRoundedRectangle (getLocalBounds().toFloat().reduced (8.0f), 14.0f, 1.0f);
}

void NyokiEditor::resized()
{
    auto area = getLocalBounds().reduced (18);

    auto header = area.removeFromTop (44);
    titleLabel.setBounds (header.removeFromLeft (200));
    reverseButton.setBounds (header.removeFromRight (120).reduced (0, 8));

    const int cellW = area.getWidth() / 3;
    const int cellH = area.getHeight() / 2;

    for (size_t i = 0; i < knobs.size(); ++i)
    {
        const int col = (int) i % 3;
        const int row = (int) i / 3;

        auto cell = juce::Rectangle<int> (area.getX() + col * cellW,
                                          area.getY() + row * cellH,
                                          cellW, cellH).reduced (4);

        knobs[i].label.setBounds (cell.removeFromTop (18));
        knobs[i].slider.setBounds (cell);
    }
}
