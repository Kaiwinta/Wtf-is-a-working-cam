/*
** EPITECH PROJECT, 2025
** Wtf-is-a-working-cam
** File description:
** ColorScalesConfig
*/

#pragma once
#include <algorithm>
#include <iostream>
#include <string>

#include "AEffectConfig.hpp"
#include "ParamUtils.hpp"

namespace camshit::effects::border {
class BorderConfig : public AEffectConfig {
   public:
    BorderConfig(std::string params) : AEffectConfig(params) {
        red = parser::utils::ParamUtils::getParamValueOrDefault<int>(params, "red", 0, [](const std::string& str) {
            return std::stoi(str);
        });
        green = parser::utils::ParamUtils::getParamValueOrDefault<int>(params, "green", 0, [](const std::string& str) {
            return std::stoi(str);
        });
        blue = parser::utils::ParamUtils::getParamValueOrDefault<int>(params, "blue", 0, [](const std::string& str) {
            return std::stoi(str);
        });
        thickness = parser::utils::ParamUtils::getParamValueOrDefault<int>(params, "thickness", 5, [](const std::string& str) {
            return std::stoi(str);
        });
        blue = std::clamp(blue, 0, 255);
        green = std::clamp(green, 0, 255);
        red = std::clamp(red, 0, 255);
        thickness = std::max(thickness, 1);
    }
    ~BorderConfig() = default;

    int getRed() const { return red; }
    int getGreen() const { return green; }
    int getBlue() const { return blue; }
    int getThickness() const { return thickness; }

   private:
    int red = 0;
    int green = 0;
    int blue = 0;
    int thickness = 5;
};
}  // namespace camshit::effects::border
