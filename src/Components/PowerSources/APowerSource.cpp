//
// Created by Ewen TALLEUX on 31/08/2025.
//

#include "APowerSource.hpp"

#include <iostream>
#include <ostream>

APowerSource::APowerSource(PowerSourceType powerSourceType)
{
    setType(powerSourceType);
    std::cout << "Power source created" << std::endl;
}

PowerSourceType APowerSource::getType() const
{
    return m_type;
}

void APowerSource::setType(PowerSourceType powerSourceType)
{
    m_type = powerSourceType;
}

float APowerSource::getVoltage() const
{
    return m_voltage;
}

void APowerSource::setVoltage(float voltage)
{
    m_voltage = voltage;
}
