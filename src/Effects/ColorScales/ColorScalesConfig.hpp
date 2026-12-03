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

namespace camshit::effects::color_scales {
class ColorScalesConfig : public AEffectConfig {
   public:
    ColorScalesConfig(int red, int green, int blue, bool disco = false)
        : red(red), green(green), blue(blue), disco(disco) {}
    ColorScalesConfig(std::string params) : AEffectConfig(params) {
        red = parser::utils::ParamUtils::getParamValueOrDefault<int>(params, "red", 0, [](const std::string& str) {
            return std::stoi(str);
        });
        green = parser::utils::ParamUtils::getParamValueOrDefault<int>(params, "green", 0, [](const std::string& str) {
            return std::stoi(str);
        });
        blue = parser::utils::ParamUtils::getParamValueOrDefault<int>(params, "blue", 0, [](const std::string& str) {
            return std::stoi(str);
        });
        if (params.find("disco") != std::string::npos) {
            disco = true;
        }

        blue = std::clamp(blue, 0, 255);
        green = std::clamp(green, 0, 255);
        red = std::clamp(red, 0, 255);
    }
    ~ColorScalesConfig() = default;

    int getRed() const { return red; }
    int getGreen() const { return green; }
    int getBlue() const { return blue; }
    bool getDisco() const { return disco; }

   private:
    int red = 0;
    int green = 0;
    int blue = 0;
    bool disco = false;
};
}  // namespace camshit::effects::color_scales
