#pragma once

#include "PluginProcessor.h"
#include <array>

class NyokiEditor : public juce::AudioProcessorEditor
{
public:
    explicit NyokiEditor (NyokiProcessor&);
    ~NyokiEditor() override = default;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    struct KnobControl
    {
        juce::Slider slider;
        juce::Label label;
        std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attachment;
    };

    NyokiProcessor& processor;

    juce::Label titleLabel;
    juce::ToggleButton reverseButton { "Reverse" };
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> reverseAttachment;

    std::array<KnobControl, 6> knobs;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (NyokiEditor)
};
