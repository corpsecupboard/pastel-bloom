#include "PluginProcessor.h"
#include "PluginEditor.h"

namespace
{
    constexpr int maxReverseSeconds = 4;
    float smoothStep (float x)
    {
        x = juce::jlimit (0.0f, 1.0f, x);
        return x * x * (3.0f - 2.0f * x);
    }
}

PastelBloomAudioProcessor::PastelBloomAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
    : AudioProcessor (BusesProperties()
        .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
        .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      parameters (*this, nullptr, "PARAMETERS", createParameterLayout())
#else
    : parameters (*this, nullptr, "PARAMETERS", createParameterLayout())
#endif
{}

PastelBloomAudioProcessor::APVTS::ParameterLayout
PastelBloomAudioProcessor::createParameterLayout()
{
    using namespace juce;
    std::vector<std::unique_ptr<RangedAudioParameter>> p;
    auto range = [](float lo, float hi, float step, float def)
    { return NormalisableRange<float> (lo, hi, step), def; };

    p.push_back (std::make_unique<AudioParameterFloat> ("BLOOM", "Bloom",
        NormalisableRange<float> (0.0f, 1.0f), 0.72f));
    p.push_back (std::make_unique<AudioParameterFloat> ("REVERSE", "Reverse",
        NormalisableRange<float> (0.05f, 1.0f), 0.55f));
    p.push_back (std::make_unique<AudioParameterFloat> ("GATE", "Gate",
        NormalisableRange<float> (0.0f, 1.0f), 0.48f));
    p.push_back (std::make_unique<AudioParameterFloat> ("SPUTTER", "Sputter",
        NormalisableRange<float> (0.0f, 1.0f), 0.32f));
    p.push_back (std::make_unique<AudioParameterFloat> ("FUZZ", "Fuzz",
        NormalisableRange<float> (0.0f, 1.0f), 0.62f));
    p.push_back (std::make_unique<AudioParameterFloat> ("MIX", "Mix",
        NormalisableRange<float> (0.0f, 1.0f), 0.55f));
    p.push_back (std::make_unique<AudioParameterFloat> ("OUTPUT", "Output",
        NormalisableRange<float> (-18.0f, 6.0f, 0.1f), -1.0f));
    return { p.begin(), p.end() };
}

void PastelBloomAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    sr = sampleRate;
    const int capacity = juce::jmax (1, (int) (sr * maxReverseSeconds));
    reverseBuffer.setSize (2, capacity);
    reverseBuffer.clear();
    writePosition = playPosition = captureLength = 0;
    playingReverse = false;
    envelope = gateGain = 0.0f;
    fuzzMemoryL = fuzzMemoryR = 0.0f;
}

bool PastelBloomAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto in = layouts.getMainInputChannelSet();
    const auto out = layouts.getMainOutputChannelSet();
    return in == out && (out == juce::AudioChannelSet::mono()
                      || out == juce::AudioChannelSet::stereo());
}

void PastelBloomAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer,
                                               juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int channels = buffer.getNumChannels();
    const int n = buffer.getNumSamples();
    if (reverseBuffer.getNumSamples() == 0) return;

    const float bloom = parameters.getRawParameterValue ("BLOOM")->load();
    const float reverse = parameters.getRawParameterValue ("REVERSE")->load();
    const float gate = parameters.getRawParameterValue ("GATE")->load();
    const float sputter = parameters.getRawParameterValue ("SPUTTER")->load();
    const float fuzz = parameters.getRawParameterValue ("FUZZ")->load();
    const float mix = parameters.getRawParameterValue ("MIX")->load();
    const float outGain = juce::Decibels::decibelsToGain (
        parameters.getRawParameterValue ("OUTPUT")->load());

    const int segment = juce::jlimit (256, reverseBuffer.getNumSamples(),
        (int) (sr * (0.12 + reverse * 0.95)));
    const float attack = std::exp (-1.0f / (float) (sr * 0.008));
    const float release = std::exp (-1.0f / (float) (sr * (0.08 + bloom * 1.8)));
    const float gateThreshold = 0.015f + gate * 0.13f;

    for (int i = 0; i < n; ++i)
    {
        float dryL = buffer.getSample (0, i);
        float dryR = channels > 1 ? buffer.getSample (1, i) : dryL;
        const float detector = 0.5f * (std::abs (dryL) + std::abs (dryR));
        envelope = detector > envelope ? attack * envelope + (1.0f - attack) * detector
                                       : release * envelope + (1.0f - release) * detector;

        // Capture a short phrase, then play that phrase backwards as a swelling texture.
        reverseBuffer.setSample (0, writePosition, dryL);
        reverseBuffer.setSample (1, writePosition, dryR);
        writePosition = (writePosition + 1) % reverseBuffer.getNumSamples();

        if (! playingReverse && writePosition % segment == 0)
        {
            captureLength = segment;
            playPosition = 0;
            playingReverse = true;
        }

        float revL = 0.0f, revR = 0.0f;
        if (playingReverse && captureLength > 0)
        {
            const int read = (writePosition - 1 - playPosition + reverseBuffer.getNumSamples())
                           % reverseBuffer.getNumSamples();
            const float fade = smoothStep (juce::jmin (1.0f,
                (float) playPosition / juce::jmax (1.0f, captureLength * 0.18f)));
            const float tail = smoothStep (juce::jmin (1.0f,
                (float) (captureLength - playPosition) / juce::jmax (1.0f, captureLength * 0.22f)));
            const float window = fade * tail;
            revL = reverseBuffer.getSample (0, read) * window;
            revR = reverseBuffer.getSample (1, read) * window;
            if (++playPosition >= captureLength) playingReverse = false;
        }

        // Bloom adds a soft, diffused feedback-like layer without an unstable feedback loop.
        const float bloomAmt = 0.25f + bloom * 1.65f;
        float wetL = dryL * 0.12f + revL * bloomAmt;
        float wetR = dryR * 0.12f + revR * bloomAmt;

        // Sputter chops the envelope into irregular rhythmic gaps.
        const float rate = 7.0f + sputter * 43.0f;
        const float phase = std::fmod ((float) (writePosition / (sr / rate + 1.0)), 1.0f);
        const float randomPulse = random.nextFloat() > (0.15f + sputter * 0.58f) ? 1.0f : 0.0f;
        const float chop = sputter < 0.001f ? 1.0f
            : (phase < (0.25f + (1.0f - sputter) * 0.55f) ? 1.0f : randomPulse);

        const float targetGate = envelope > gateThreshold ? 1.0f : (gate > 0.01f ? 0.0f : 1.0f);
        gateGain += (targetGate - gateGain) * (targetGate > gateGain ? 0.18f : 0.045f);
        wetL *= gateGain * chop;
        wetR *= gateGain * chop;

        // Asymmetric, slightly smoothed diode-style fuzz.
        const float drive = 1.0f + fuzz * 18.0f;
        wetL = std::tanh (wetL * drive + fuzzMemoryL * fuzz * 0.18f);
        wetR = std::tanh (wetR * drive + fuzzMemoryR * fuzz * 0.18f);
        fuzzMemoryL = wetL * 0.35f;
        fuzzMemoryR = wetR * 0.35f;

        const float yL = (dryL * (1.0f - mix) + wetL * mix) * outGain;
        const float yR = (dryR * (1.0f - mix) + wetR * mix) * outGain;
        buffer.setSample (0, i, yL);
        if (channels > 1) buffer.setSample (1, i, yR);
    }
}

juce::AudioProcessorEditor* PastelBloomAudioProcessor::createEditor()
{ return new PastelBloomAudioProcessorEditor (*this); }

void PastelBloomAudioProcessor::getStateInformation (juce::MemoryBlock& dest)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, dest);
}

void PastelBloomAudioProcessor::setStateInformation (const void* data, int size)
{
    std::unique_ptr<juce::XmlElement> xml (getXmlFromBinary (data, size));
    if (xml && xml->hasTagName (parameters.state.getType()))
        parameters.replaceState (juce::ValueTree::fromXml (*xml));
}
