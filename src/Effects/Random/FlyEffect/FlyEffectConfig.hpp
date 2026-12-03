/*
** EPITECH PROJECT, 2025
** Wtf-is-a-working-cam
** File description:
** FlyEffectConfig
*/

#pragma once

#include <iostream>
#include <string>

#include "AEffectConfig.hpp"
#include "ParamUtils.hpp"

namespace camshit::effects::random::flyEffect {
class FlyEffectConfig : public AEffectConfig {
   public:
    FlyEffectConfig(unsigned int frequency)
        : frequency(frequency) {}
    FlyEffectConfig(std::string params) : AEffectConfig(params) {
        frequency = parser::utils::ParamUtils::getParamValueOrDefault<unsigned int>(params, "frequency", 1, [](const std::string& str) {
            return std::stoi(str);
        });
    }
    ~FlyEffectConfig() = default;

    unsigned int frequency = 0;
};
}  // namespace camshit::effects::random::flyEffect
