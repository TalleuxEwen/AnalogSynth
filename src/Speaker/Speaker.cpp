//
// Created by Ewen TALLEUX on 31/08/2025.
//

#include "Speaker.hpp"
#include <iostream>
#include <utility>

Speaker::Speaker::Speaker(unsigned int bufferFrames, unsigned int sampleRate, std::shared_ptr<ACPowerSource> powerSource)
    : m_rtAudio(RtAudio::MACOSX_CORE),
      m_bufferFrames(bufferFrames),
      m_sampleRate(sampleRate),
      m_powerSource(std::move(powerSource))
{
    RtAudio::StreamParameters outParams;
    outParams.deviceId = m_rtAudio.getDefaultOutputDevice();
    outParams.nChannels = m_channels;
    outParams.firstChannel = 0;

    unsigned int usedBufferFrames = m_bufferFrames;

    try {
        if (m_rtAudio.isStreamOpen()) {
            m_rtAudio.closeStream();
        }
        m_rtAudio.openStream(&outParams, nullptr, RTAUDIO_FLOAT32, m_sampleRate, &usedBufferFrames, &Speaker::callback, this);
        m_rtAudio.startStream();
    } catch (const RtAudioErrorType &e) {
        std::cerr << "RtAudio error (open/start): " << e << std::endl;
        throw;
    }
}

Speaker::Speaker::~Speaker()
{
    try {
        if (m_rtAudio.isStreamRunning()) {
            m_rtAudio.stopStream();
        }
    } catch (const RtAudioErrorType &e) {
        std::cerr << "RtAudio error (stop): " << e << std::endl;
    }
    if (m_rtAudio.isStreamOpen()) {
        try {
            m_rtAudio.closeStream();
        } catch (const RtAudioErrorType &e) {
            std::cerr << "RtAudio error (close): " << e << std::endl;
        }
    }
}

int Speaker::Speaker::callback(void *outputBuffer, void *inputBuffer, unsigned int nBufferFrames, double streamTime, RtAudioStreamStatus status, void *userData)
{
    auto *speaker = static_cast<Speaker *>(userData);

    if (!outputBuffer) {
        return 0;
    }

    for (unsigned int i = 0; i < nBufferFrames; i++)
    {
        float sampleValue = speaker->m_powerSource->getPower()->getValue();
        for (unsigned int channel = 0; channel < speaker->m_channels; channel++)
        {
            static_cast<float *>(outputBuffer)[i * speaker->m_channels + channel] = sampleValue;
        }
    }

    std::cout << "Output buffer : " << std::endl;
    for (unsigned int i = 0; i < nBufferFrames * speaker->m_channels; i++)
    {
        std::cout << static_cast<float *>(outputBuffer)[i] << " ";
    }
    std::cout << std::endl;


    return 0;
}
