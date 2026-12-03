/*
** EPITECH PROJECT, 2025
** Wtf-is-a-working-cam
** File description:
** MiddleDuplicationConfig
*/

#pragma once

#include <nlohmann/json.hpp>
#include <string>

#include "AEffectConfig.hpp"

namespace camshit::effects::random::middleDuplication {
class MiddleDuplicationConfig : public AEffectConfig {
   public:
    MiddleDuplicationConfig(bool switchRed, bool switchGreen, bool switchBlue)
        : switchRed(switchRed), switchGreen(switchGreen), switchBlue(switchBlue) {}
    MiddleDuplicationConfig(const nlohmann::json& settings) : AEffectConfig(settings) {
        switchRed = settings.value("red", false);
        switchGreen = settings.value("green", false);
        switchBlue = settings.value("blue", false);
    }
    ~MiddleDuplicationConfig() = default;

    bool switchRed = false;
    bool switchGreen = false;
    bool switchBlue = false;
};
}  // namespace camshit::effects::random::middleDuplication
