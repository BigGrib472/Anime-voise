#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"

class AnimeVoiceEditor : public juce::AudioProcessorEditor
{
public:
    explicit AnimeVoiceEditor(AnimeVoiceProcessor&);
    ~AnimeVoiceEditor() override = default;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    AnimeVoiceProcessor& proc;

    juce::Slider pitch, bright, drive, mix, vibRate, vibDepth, output;
    juce::Label  pitchL, brightL, driveL, mixL, vibRateL, vibDepthL, outputL;

    using Att = juce::AudioProcessorValueTreeState::SliderAttachment;
    std::unique_ptr<Att> aPitch, aBright, aDrive, aMix, aVibRate, aVibDepth, aOutput;

    void setup(juce::Slider&, juce::Label&, const juce::String&);
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AnimeVoiceEditor)
};
