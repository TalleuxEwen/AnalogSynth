//
// Created by Ewen TALLEUX on 31/08/2025.
//

#pragma once

namespace Signal
{
    class Signal
    {
    public:
        explicit Signal(float value);
        ~Signal() = default;

        float getValue() const;

        void setValue(float value);

    private:
        float m_value{};
    };
}

