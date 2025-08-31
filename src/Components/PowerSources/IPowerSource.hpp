//
// Created by Ewen TALLEUX on 31/08/2025.
//


#pragma once

#include <memory>
#include "../../Signal/Signal.hpp"

namespace PowerSources
{
    enum class PowerSourceType
    {
        Unknown,
        AC,
        DC
    };

    class IPowerSource
    {
        public:
            virtual ~IPowerSource() = default;

            virtual std::shared_ptr<Signal::Signal> getPower() = 0;

        protected:
            PowerSourceType m_type = PowerSourceType::Unknown;
            float m_voltage{};

    };
}