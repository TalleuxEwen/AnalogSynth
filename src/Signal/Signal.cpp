//
// Created by Ewen TALLEUX on 31/08/2025.
//

#include "Signal.hpp"

Signal::Signal::Signal(float value)
{
    m_value = value;
}

float Signal::Signal::getValue() const
{
    return m_value;
}

void Signal::Signal::setValue(float value)
{
    m_value = value;
}


