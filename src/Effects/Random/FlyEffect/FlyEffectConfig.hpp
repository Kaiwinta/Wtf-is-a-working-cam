/*
** EPITECH PROJECT, 2025
** Wtf-is-a-working-cam
** File description:
** FlyEffectConfig
*/

#pragma once

#include <nlohmann/json.hpp>
#include <string>

#include "AEffectConfig.hpp"

namespace camshit::effects::random::flyEffect {
class FlyEffectConfig : public AEffectConfig {
   public:
    FlyEffectConfig(unsigned int frequency)
        : frequency(frequency) {}
    FlyEffectConfig(const nlohmann::json& settings) : AEffectConfig(settings) {
        frequency = settings.value("frequency", 1u);
    }
    ~FlyEffectConfig() = default;

    unsigned int frequency = 0;
};
}  // namespace camshit::effects::random::flyEffect
