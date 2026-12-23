#include "PluginEditor.h"

namespace
{
    const juce::Colour black  { 0xff111114 };
    const juce::Colour panel  { 0xff1b1b20 };
    const juce::Colour pink   { 0xffffa8c8 };
    const juce::Colour pale   { 0xffffd8e5 };
    const juce::Colour muted  { 0xff8e858c };
}

PastelBloomAudioProcessorEditor::PastelBloomAudioProcessorEditor
    (PastelBloomAudioProcessor& p) : AudioProcessorEditor (&p), audioProcessor (p)
{
    setSize (620, 390);
    logo.setText ("PASTEL BLOOM", juce::dontSendNotification);
    logo.setFont (juce::Font (juce::FontOptions (28.0f, juce::Font::bold)));
    logo.setColour (juce::Label::textColourId, pink);
    logo.setJustificationType (juce::Justification::centredLeft);
    addAndMakeVisible (logo);

    styleSlider (bloom, bloomLabel, "BLOOM");
    styleSlider (reverse, reverseLabel, "REVERSE");
    styleSlider (gate, gateLabel, "GATE");
    styleSlider (sputter, sputterLabel, "SPUTTER");
    styleSlider (fuzz, fuzzLabel, "FUZZ");
    styleSlider (mix, mixLabel, "MIX");
    styleSlider (output, outputLabel, "OUTPUT");

    auto& apvts = audioProcessor.parameters;
    bloomAttach   = std::make_unique<Attachment> (apvts, "BLOOM", bloom);
    reverseAttach = std::make_unique<Attachment> (apvts, "REVERSE", reverse);
    gateAttach    = std::make_unique<Attachment> (apvts, "GATE", gate);
    sputterAttach = std::make_unique<Attachment> (apvts, "SPUTTER", sputter);
    fuzzAttach    = std::make_unique<Attachment> (apvts, "FUZZ", fuzz);
    mixAttach     = std::make_unique<Attachment> (apvts, "MIX", mix);
    outputAttach  = std::make_unique<Attachment> (apvts, "OUTPUT", output);
}

void PastelBloomAudioProcessorEditor::styleSlider
    (juce::Slider& s, juce::Label& l, const juce::String& name)
{
    s.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 68, 20);
    s.setColour (juce::Slider::rotarySliderFillColourId, pink);
    s.setColour (juce::Slider::rotarySliderOutlineColourId, 0xff49434a);
    s.setColour (juce::Slider::thumbColourId, pale);
    s.setColour (juce::Slider::textBoxTextColourId, pale);
    s.setColour (juce::Slider::textBoxBackgroundColourId, panel);
    s.setColour (juce::Slider::textBoxOutlineColourId, 0xff39343a);
    l.setText (name, juce::dontSendNotification);
    l.setFont (juce::Font (juce::FontOptions (11.0f, juce::Font::bold)));
    l.setColour (juce::Label::textColourId, muted);
    l.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (s);
    addAndMakeVisible (l);
}

void PastelBloomAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (black);
    auto area = getLocalBounds().toFloat();
    g.setColour (panel);
    g.fillRoundedRectangle (area.reduced (12.0f).withTrimmedTop (64.0f), 12.0f);
    g.setColour (pink.withAlpha (0.7f));
    g.drawRoundedRectangle (area.reduced (12.0f), 12.0f, 1.2f);
    g.setColour (muted);
    g.setFont (juce::Font (juce::FontOptions (10.0f)));
    g.drawText ("REVERSE SMEAR  /  GATED FUZZ  /  UNSTABLE BEAUTY",
                28, 57, 560, 18, juce::Justification::left);
    g.setColour (pink.withAlpha (0.35f));
    g.drawLine (28.0f, 82.0f, 592.0f, 82.0f, 1.0f);
    g.setColour (muted);
    g.drawText ("SHADOW CABINET AUDIO     •     VST3 EFFECT",
                28, 358, 560, 16, juce::Justification::centredLeft);
}

void PastelBloomAudioProcessorEditor::resized()
{
    logo.setBounds (28, 17, 400, 38);
    const int xs[] = { 30, 145, 260, 375, 490 };
    juce::Slider* first[] = { &bloom, &reverse, &gate, &sputter, &fuzz };
    juce::Label* labels[] = { &bloomLabel, &reverseLabel, &gateLabel, &sputterLabel, &fuzzLabel };
    for (int i = 0; i < 5; ++i)
    {
        labels[i]->setBounds (xs[i], 102, 90, 20);
        first[i]->setBounds (xs[i], 124, 90, 125);
    }
    mixLabel.setBounds (150, 267, 120, 20);
    mix.setBounds (150, 286, 120, 62);
    outputLabel.setBounds (350, 267, 120, 20);
    output.setBounds (350, 286, 120, 62);
}
