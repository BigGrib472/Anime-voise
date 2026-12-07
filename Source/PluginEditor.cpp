#include "PluginEditor.h"

AnimeVoiceEditor::AnimeVoiceEditor(AnimeVoiceProcessor& p)
    : AudioProcessorEditor(&p), proc(p)
{
    setup(pitch,    pitchL,    "Pitch (st)");
    setup(bright,   brightL,   "Brightness");
    setup(drive,    driveL,    "Drive");
    setup(mix,      mixL,      "Mix");
    setup(vibRate,  vibRateL,  "Vibrato Rate");
    setup(vibDepth, vibDepthL, "Vibrato Depth");
    setup(output,   outputL,   "Output (dB)");

    aPitch    = std::make_unique<Att>(proc.apvts, "pitch",        pitch);
    aBright   = std::make_unique<Att>(proc.apvts, "brightness",   bright);
    aDrive    = std::make_unique<Att>(proc.apvts, "drive",        drive);
    aMix      = std::make_unique<Att>(proc.apvts, "mix",          mix);
    aVibRate  = std::make_unique<Att>(proc.apvts, "vibratoRate",  vibRate);
    aVibDepth = std::make_unique<Att>(proc.apvts, "vibratoDepth", vibDepth);
    aOutput   = std::make_unique<Att>(proc.apvts, "output",       output);

    setSize(420, 340);
}

void AnimeVoiceEditor::setup(juce::Slider& s, juce::Label& l, const juce::String& name)
{
    s.setSliderStyle(juce::Slider::LinearHorizontal);
    s.setTextBoxStyle(juce::Slider::TextBoxRight, false, 60, 20);
    l.setText(name, juce::dontSendNotification);
    l.setJustificationType(juce::Justification::centredLeft);
    addAndMakeVisible(s);
    addAndMakeVisible(l);
}

void AnimeVoiceEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour::fromRGB(30, 25, 40));
    g.setColour(juce::Colours::pink);
    g.setFont(22.0f);
    g.drawText("ANIME VOICE", getLocalBounds().removeFromTop(40),
               juce::Justification::centred);
}

void AnimeVoiceEditor::resized()
{
    auto r = getLocalBounds().reduced(12).withTrimmedTop(40);
    const int rowH = r.getHeight() / 7;

    auto next = [&](juce::Slider& s, juce::Label& l)
    {
        auto row = r.removeFromTop(rowH);
        l.setBounds(row.removeFromLeft(120));
        s.setBounds(row);
    };

    next(pitch,    pitchL);
    next(bright,   brightL);
    next(drive,    driveL);
    next(mix,      mixL);
    next(vibRate,  vibRateL);
    next(vibDepth, vibDepthL);
    next(output,   outputL);
}
