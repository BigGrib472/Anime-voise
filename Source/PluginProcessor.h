#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>

class AnimeVoiceProcessor : public juce::AudioProcessor
{
public:
    AnimeVoiceProcessor();
    ~AnimeVoiceProcessor() override = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override                       { return true; }
    const juce::String getName() const override           { return "Anime Voice"; }
    bool acceptsMidi() const override                     { return false; }
    bool producesMidi() const override                    { return false; }
    bool isMidiEffect() const override                    { return false; }
    double getTailLengthSeconds() const override          { return 0.5; }
    int getNumPrograms() override                         { return 1; }
    int getCurrentProgram() override                      { return 0; }
    void setCurrentProgram(int) override                  {}
    const juce::String getProgramName(int) override       { return {}; }
    void changeProgramName(int, const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int) override;

    juce::AudioProcessorValueTreeState apvts;

private:
    juce::AudioProcessorValueTreeState::ParameterLayout createParameters();

    juce::dsp::PitchShifter<float> pitchShifter;
    juce::dsp::ProcessSpec         spec {};

    float lfoPhase = 0.0f;

    std::atomic<float>* pitchParam    = nullptr;
    std::atomic<float>* brightParam   = nullptr;
    std::atomic<float>* driveParam    = nullptr;
    std::atomic<float>* mixParam      = nullptr;
    std::atomic<float>* vibRateParam  = nullptr;
    std::atomic<float>* vibDepthParam = nullptr;
    std::atomic<float>* outputParam   = nullptr;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AnimeVoiceProcessor)
};
