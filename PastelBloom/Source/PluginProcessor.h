#pragma once
#include <JuceHeader.h>

class PastelBloomAudioProcessor final : public juce::AudioProcessor
{
public:
    PastelBloomAudioProcessor();
    ~PastelBloomAudioProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "Pastel Bloom"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 8.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;

    using APVTS = juce::AudioProcessorValueTreeState;
    APVTS parameters;

private:
    static APVTS::ParameterLayout createParameterLayout();

    juce::AudioBuffer<float> reverseBuffer;
    int writePosition = 0;
    int captureLength = 0;
    int playPosition = 0;
    bool playingReverse = false;
    float envelope = 0.0f;
    float gateGain = 0.0f;
    float fuzzMemoryL = 0.0f, fuzzMemoryR = 0.0f;
    double sr = 44100.0;
    juce::Random random;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PastelBloomAudioProcessor)
};
