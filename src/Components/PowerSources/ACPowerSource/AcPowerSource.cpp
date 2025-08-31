//
// Created by Ewen TALLEUX on 31/08/2025.
//

#include "AcPowerSource.hpp"
#include "../../../Signal/Signal.hpp"

#include <iostream>
#include <ostream>
#include <cmath>

ACPowerSource::ACPowerSource(float voltage, float frequency, float sampleRate, float stepSeconds)
    : APowerSource(PowerSourceType::AC)
{
    setVoltage(voltage);
    setFrequency(frequency);
    m_sampleRate = sampleRate;
    m_stepSeconds = stepSeconds;
    std::cout << "AC power source created" << std::endl;
}

std::shared_ptr<Signal::Signal> ACPowerSource::getPower()
{
    constexpr double PI = 3.14159265358979323846;

    double t = 0.0; // temps utilisé pour cet échantillon

    if (m_stepSeconds > 0.0f) {
        // Mode "step": on avance le temps d'un pas fixe
        m_time += static_cast<double>(m_stepSeconds);
        t = m_time;
    } else if (m_sampleRate > 0.0f) {
        // Mode "sampleRate": temps exact de l'échantillon n
        t = static_cast<double>(m_sampleIndex) / static_cast<double>(m_sampleRate);
        ++m_sampleIndex;
    } else {
        // Pas d'info de temps -> valeur nulle
        return std::make_shared<Signal::Signal>(0.0f);
    }

    const double omega = 2.0 * PI * static_cast<double>(m_frequency); // rad/s
    const double phase = m_startPhase + omega * t;

    float value = getVoltage() * static_cast<float>(std::sin(phase));
    return std::make_shared<Signal::Signal>(value);
}

float ACPowerSource::getFrequency() const
{
    return m_frequency;
}

void ACPowerSource::setFrequency(float frequency)
{
    m_frequency = frequency;
}
