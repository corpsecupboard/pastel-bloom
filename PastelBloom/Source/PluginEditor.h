#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class PastelBloomAudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    explicit PastelBloomAudioProcessorEditor (PastelBloomAudioProcessor&);
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    PastelBloomAudioProcessor& audioProcessor;
    juce::Label logo;
    juce::Slider bloom, reverse, gate, sputter, fuzz, mix, output;
    juce::Label bloomLabel, reverseLabel, gateLabel, sputterLabel, fuzzLabel, mixLabel, outputLabel;

    using Attachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    std::unique_ptr<Attachment> bloomAttach, reverseAttach, gateAttach,
        sputterAttach, fuzzAttach, mixAttach, outputAttach;

    void styleSlider (juce::Slider&, juce::Label&, const juce::String&);
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PastelBloomAudioProcessorEditor)
};
