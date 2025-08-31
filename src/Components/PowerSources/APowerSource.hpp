//
// Created by Ewen TALLEUX on 31/08/2025.
//

#pragma once

#include "IPowerSource.hpp"

using namespace PowerSources;

class APowerSource : IPowerSource
{
    public:
        explicit APowerSource(PowerSourceType powerSourceType);

        PowerSourceType getType() const;

        void setType(PowerSourceType powerSourceType);

        float getVoltage() const;

        void setVoltage(float voltage);


};
