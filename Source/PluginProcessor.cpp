Pitch + vibDepth * 1.0f * lfo;

    lfoPhase += vibRate * static_cast<float>(numSamples) / sr;
    lfoPhase = std::fmod(lfoPhase, 1.0f);

    pitchShifter.setShiftSemitones(totalSemitones);

    juce::dsp::AudioBlock<float> block(buffer);
    juce::dsp::ProcessContextReplacing<float> ctx(block);
    pitchShifter.process(ctx);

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

    const float bright = brightParam->load();
    if (std::abs(bright - 0.5f) > 0.001f)
    {
        const float gainDb = (bright - 0.5f) * 2.0f * 12.0f;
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
