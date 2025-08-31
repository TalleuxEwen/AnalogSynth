//
// Created by Ewen TALLEUX on 31/08/2025.
//

#pragma once
#include "../APowerSource.hpp"
#include <memory>
#include <cstdint>

class ACPowerSource : public APowerSource
{
public:
    // sampleRate et stepSeconds sont optionnels:
    // - si stepSeconds > 0, on l'utilise (prioritaire)
    // - sinon, si sampleRate > 0, on utilise n/sampleRate
    // - sinon, dt = 0 -> 0
    explicit ACPowerSource(float voltage, float frequency, float sampleRate = 0.0f, float stepSeconds = 0.0f);
    ~ACPowerSource() override = default;

    std::shared_ptr<Signal::Signal> getPower() override;

    float getFrequency() const;
    void setFrequency(float frequency);

    float getSampleRate() const { return m_sampleRate; }
    void setSampleRate(float sr) { m_sampleRate = sr; }

    float getStepSeconds() const { return m_stepSeconds; }
    void setStepSeconds(float dt) { m_stepSeconds = dt; }

    // Optionnel: décaler la phase de départ (en radians)
    void setStartPhase(double radians) { m_startPhase = radians; }

private:
    // Paramètres du signal
    float m_frequency{0.0f};    // Hz
    float m_sampleRate{0.0f};   // échantillons / seconde
    float m_stepSeconds{0.0f};  // secondes (si > 0, utilisé comme dt)

    // État interne
    mutable std::uint64_t m_sampleIndex{0}; // n (pour le mode sampleRate)
    mutable double m_time{0.0};             // t cumulé en secondes (pour le mode step)
    double m_startPhase{0.0};               // phase de départ optionnelle
};