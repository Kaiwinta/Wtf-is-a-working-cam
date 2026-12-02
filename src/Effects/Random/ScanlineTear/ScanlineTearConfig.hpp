/*
** EPITECH PROJECT, 2025
** Wtf-is-a-working-cam
** File description:
** ScanlineTearConfig
*/

#pragma once

#include <algorithm>
#include <string>

#include "AEffectConfig.hpp"
#include "ParamUtils.hpp"

namespace camshit::effects::random::scanlineTear {
    class ScanlineTearConfig : public AEffectConfig {
    public:
        ScanlineTearConfig() = default;
        explicit ScanlineTearConfig(const std::string& params) : AEffectConfig(params) {
            bandHeight = parser::utils::ParamUtils::getParamValueOrDefault<int>(
                params, "bandHeight", 6, [](const std::string& value) {
                    return std::stoi(value);
                });
            maxOffset = parser::utils::ParamUtils::getParamValueOrDefault<int>(
                params, "maxOffset", 48, [](const std::string& value) {
                    return std::stoi(value);
                });
            intensity = parser::utils::ParamUtils::getParamValueOrDefault<int>(
                params, "intensity", 75, [](const std::string& value) {
                    return std::stoi(value);
                });
            rgbOffset = parser::utils::ParamUtils::getParamValueOrDefault<int>(
                params, "rgbOffset", 3, [](const std::string& value) {
                    return std::stoi(value);
                });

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
}
