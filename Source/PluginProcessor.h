#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <cmath>

// Наш собственный питч-шифтер (раз в JUCE встроенного нет)
class PitchShifter
{
public:
    void prepare(double sampleRate)
    {
        this->sampleRate = sampleRate;
        bufferSize = (int)(sampleRate * 2.0);
        buffer.setSize(2, bufferSize);
        buffer.clear();
        writePos = 0;
        phase1 = 0.0f;
        phase2 = 0.5f;
        windowSize = 2048;
    }

    void setShift(float semitones)
    {
        ratio = std::pow(2.0f, semitones / 12.0f);
    }

    void process(juce::AudioBuffer<float>& audioBuffer)
    {
        int numSamples = audioBuffer.getNumSamples();
        int numChannels = audioBuffer.getNumChannels();

        for (int i = 0; i < numSamples; ++i)
        {
            for (int ch = 0; ch < juce::jmin(2, numChannels); ++ch)
            {
                buffer.setSample(ch, writePos, audioBuffer.getSample(ch, i));
            }

            float outL = 0.0f;
            float outR = 0.0f;

            for (int ch = 0; ch < juce::jmin(2, numChannels); ++ch)
            {
                float readPos1 = writePos - (1.0f - phase1) * windowSize;
                int rp1 = (int)readPos1;
                float f1 = readPos1 - rp1;
                while (rp1 < 0) rp1 += bufferSize;
                rp1 = rp1 % bufferSize;
                int rp1_next = (rp1 + 1) % bufferSize;
                float s1 = buffer.getSample(ch, rp1) * (1.0f - f1) + buffer.getSample(ch, rp1_next) * f1;

                float readPos2 = writePos - (1.0f - phase2) * windowSize;
                int rp2 = (int)readPos2;
                float f2 = readPos2 - rp2;
                while (rp2 < 0) rp2 += bufferSize;
                rp2 = rp2 % bufferSize;
                int rp2_next = (rp2 + 1) % bufferSize;
                float s2 = buffer.getSample(ch, rp2) * (1.0f - f2) + buffer.getSample(ch, rp2_next) * f2;

                float w1 = 0.5f - 0.5f * std::cos(phase1 * juce::MathConstants<float>::twoPi);
                float w2 = 0.5f - 0.5f * std::cos(phase2 * juce::MathConstants<float>::twoPi);

                float mixed = s1 * w1 + s2 * w2;
                if (ch == 0) outL = mixed;
                else if (ch == 1) outR = mixed;
            }

            audioBuffer.setSample(0, i, outL);
            if (numChannels > 1) audioBuffer.setSample(1, i, outR);

            writePos++;
            if (writePos >= bufferSize) writePos = 0;

            float phaseInc = (ratio - 1.0f) / (float)windowSize;
            
            phase1 += phaseInc;
            if (phase1 >= 1.0f) phase1 -= 1.0f;
            if (phase1 < 0.0f) phase1 += 1.0f;

            phase2 += phaseInc;
            if (phase2 >= 1.0f) phase2 -= 1.0f;
            if (phase2 < 0.0f) phase2 += 1.0f;
        }
    }

private:
    double sampleRate = 44100.0;
    int bufferSize = 0;
    juce::AudioBuffer<float> buffer;
    int writePos = 0;
    float ratio = 1.0f;
    float phase1 = 0.0f;
    float phase2 = 0.5f;
    int windowSize = 2048;
};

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

    PitchShifter pitchShifter; // Используем наш новый класс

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
