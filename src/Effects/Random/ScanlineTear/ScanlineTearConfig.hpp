/*
** EPITECH PROJECT, 2025
** Wtf-is-a-working-cam
** File description:
** ScanlineTearConfig
*/

#pragma once

#include <algorithm>
#include <nlohmann/json.hpp>
#include <string>

#include "AEffectConfig.hpp"

namespace camshit::effects::random::scanlineTear {
class ScanlineTearConfig : public AEffectConfig {
   public:
    ScanlineTearConfig() = default;
    explicit ScanlineTearConfig(const nlohmann::json& settings) : AEffectConfig(settings) {
        bandHeight = settings.value("bandHeight", 6);
        maxOffset = settings.value("maxOffset", 48);
        intensity = settings.value("intensity", 75);
        rgbOffset = settings.value("rgbOffset", 3);

        bandHeight = std::max(1, bandHeight);
        maxOffset = std::max(0, maxOffset);
        intensity = std::clamp(intensity, 0, 100);
        rgbOffset = std::max(0, rgbOffset);
    }

    int bandHeight = 6;
    int maxOffset = 48;
    int intensity = 75;
    int rgbOffset = 3;
};
}  // namespace camshit::effects::random::scanlineTear
