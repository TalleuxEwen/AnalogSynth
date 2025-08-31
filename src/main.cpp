//
// Created by Ewen TALLEUX on 31/08/2025.
//

#include <iostream>
#include <ostream>
#include <thread>

#include "Components/IComponent.hpp"
#include "Components/PowerSources/ACPowerSource/AcPowerSource.hpp"
#include "Speaker/Speaker.hpp"

int main()
{
    ACPowerSource acPowerSource(0.01f, 440.f, 44100.f); // 120V, 60Hz, 1000 échantillons/seconde
    Speaker::Speaker speaker(1024, 44100, std::make_shared<ACPowerSource>(acPowerSource));
    //timer de 10 secondes
    std::this_thread::sleep_for(std::chrono::seconds(10));
    return 0;
}
