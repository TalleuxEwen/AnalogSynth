//
// Created by Ewen TALLEUX on 31/08/2025.
//

#pragma once

#include "RtAudio.h"
#include "Components/PowerSources/ACPowerSource/AcPowerSource.hpp"

namespace Speaker
{
    class Speaker
    {
        public:
            Speaker(unsigned int bufferFrames, unsigned int sampleRate, std::shared_ptr<ACPowerSource> powerSource);
            ~Speaker();

            static int callback(void *outputBuffer, void *inputBuffer, unsigned int nBufferFrames, double streamTime, RtAudioStreamStatus status, void *userData);

        private:
            RtAudio m_rtAudio;
            unsigned int m_bufferFrames;
            unsigned int m_sampleRate;
            unsigned int m_channels{2};

            std::shared_ptr<ACPowerSource> m_powerSource;
    };
}
