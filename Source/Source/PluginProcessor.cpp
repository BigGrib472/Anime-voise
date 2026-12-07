#include "PluginProcessor.h"
#include "PluginEditor.h"

AnimeVoiceProcessor::AnimeVoiceProcessor()
    : AudioProcessor(BusesProperties()
        .withInput ("Input",  juce::AudioChannelSet::stereo(), true)
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "PARAMETERS", createParameters())
{
    pitchParam    = apvts.getRawParameterValue("pitch");
    brightParam   = apvts.getRawParameterValue("brightness");
    driveParam    = apvts.getRawParameterValue("drive");
    mixParam      = apvts.getRawParameterValue("mix");
    vibRateParam  = apvts.getRawParameterValue("vibratoRate");
    vibDepthParam = apvts.getRawParameterValue("vibratoDepth");
    outputParam   = apvts.getRawParameterValue("output");
}

juce::AudioProcessorValueTreeState::ParameterLayout
AnimeVoiceProcessor::createParameters()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "pitch", "Pitch",
        juce::NormalisableRange<float>(-12.0f, 12.0f, 0.01f), 5.0f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "brightness", "Brightness",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.6f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "drive", "Drive",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.15f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "mix", "Mix",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 1.0f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "vibratoRate", "Vibrato Rate",
        juce::NormalisableRange<float>(0.5f, 10.0f, 0.01f), 5.5f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "vibratoDepth", "Vibrato Depth",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.15f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "output", "Output",
        juce::NormalisableRange<float>(-24.0f, 12.0f, 0.1f), 0.0f));

    return layout;
}

void AnimeVoiceProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    spec.sampleRate       = sampleRate;
    spec.maximumBlockSize = static_cast<juce::uint32>(samplesPerBlock);
    spec.numChannels      = static_cast<juce::uint32>(getTotalNumOutputChannels());

    pitchShifter.prepare(spec);
    pitchShifter.reset();
    lfoPhase = 0.0f;
}

void AnimeVoiceProcessor::releaseResources() { pitchShifter.reset(); }

bool AnimeVoiceProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    const auto& out = layouts.getMainOutputChannelSet();
    if (out != juce::AudioChannelSet::mono()
        && out != juce::AudioChannelSet::stereo()) return false;
    return out == layouts.getMainInputChannelSet();
}

void AnimeVoiceProcessor::processBlock(juce::AudioBuffer<float>& buffer,
                                       juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    const int numSamples  = buffer.getNumSamples();
    const int numChannels = buffer.getNumChannels();
    const float mix = mixParam->load();

    juce::AudioBuffer<float> dry;
    if (mix < 1.0f) dry.makeCopyOf(buffer);

    // --- Vibrato через модуляцию тона (обновляется поблочно) ---
    const float basePitch = pitchParam->load();
    const float vibRate   = vibRateParam->load();
    const float vibDepth  = vibDepthParam->load();
    const float sr        = static_cast<float>(spec.sampleRate);

    const float lfo = std::sin(lfoPhase * juce::MathConstants<float>::twoPi);
    const float totalSemitones = basePitch + vibDepth * 1.0f * lfo;

    lfoPhase += vibRate * static_cast<float>(numSamples) / sr;
    lfoPhase = std::fmod(lfoPhase, 1.0f);

    pitchShifter.setShiftSemitones(totalSemitones);

    juce::dsp::AudioBlock<float> block(buffer);
    juce::dsp::ProcessContextReplacing<float> ctx(block);
    pitchShifter.process(ctx);

    // --- Saturation (лёгкий tanh) ---
    const float drive = driveParam->load();
    if (drive > 0.0f)
    {
        const float k = 1.0f + drive * 6.0f;
        const float n = std::tanh(k);
        for (int ch = 0; ch < numChannels; ++ch)
        {
            auto* d = buffer.getWritePointer(ch);
            for (int i = 0; i < numSamples; ++i)
                d[i] = std::tanh(d[i] * k) / n;
        }
    }

    // --- Brightness (однополюсный high-shelf) ---
    const float bright = brightParam->load();
    if (std::abs(bright - 0.5f) > 0.001f)
    {
        const float gainDb = (bright - 0.5f) * 2.0f * 12.0f; // ±12 dB
        const float gain   = juce::Decibels::decibelsToGain(gainDb);
        for (int ch = 0; ch < numChannels; ++ch)
        {
            auto* d = buffer.getWritePointer(ch);
            float lp = 0.0f;
            constexpr float a = 0.08f;
            for (int i = 0; i < numSamples; ++i)
            {
                lp += a * (d[i] - lp);
                const float hp = d[i] - lp;
                d[i] = lp + hp * gain;
            }
        }
    }

    // --- Dry/Wet ---
    if (mix < 1.0f && dry.getNumSamples() > 0)
    {
        for (int ch = 0; ch < numChannels; ++ch)
        {
            auto* w = buffer.getWritePointer(ch);
            const auto* d = dry.getReadPointer(ch);
            for (int i = 0; i < numSamples; ++i)
                w[i] = d[i] * (1.0f - mix) + w[i] * mix;
        }
    }

    // --- Output gain ---
    buffer.applyGain(juce::Decibels::decibelsToGain(outputParam->load()));
}

juce::AudioProcessorEditor* AnimeVoiceProcessor::createEditor()
{
    return new AnimeVoiceEditor(*this);
}

void AnimeVoiceProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void AnimeVoiceProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, sizeInBytes));
    if (xml && xml->hasTagName(apvts.state.getType()))
        apvts.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new AnimeVoiceProcessor();
}
