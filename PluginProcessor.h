#pragma once

#include <juce_audio_processors/juce_audio_processors.h>

// Nyoki: a glitch / stutter effect.
// It continuously records audio into a ring buffer, and every "Slice" ms
// it may (based on "Chance") freeze the last slice and repeat it, optionally
// reversed and/or pitch-shifted.
class NyokiProcessor : public juce::AudioProcessor
{
public:
    NyokiProcessor();
    ~NyokiProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "Nyoki"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState apvts;

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    float readInterpolated (int channel, int start, float index) const;

    juce::AudioBuffer<float> ring;   // 2 seconds of recorded audio
    int ringSize = 0;
    int writePos = 0;
    int captured = 0;                // samples captured since last slice decision

    bool frozen = false;
    int freezeStart = 0;             // ring index where the frozen slice begins
    float readPos = 0.0f;            // fractional read position within the slice
    int framesLeft = 0;              // output samples remaining in the freeze

    double sampleRate = 44100.0;
    juce::Random rng;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (NyokiProcessor)
};
