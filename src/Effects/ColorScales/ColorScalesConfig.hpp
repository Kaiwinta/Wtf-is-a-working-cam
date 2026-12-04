/*
** EPITECH PROJECT, 2025
** Wtf-is-a-working-cam
** File description:
** ColorScalesConfig
*/

#pragma once
#include <algorithm>
#include <nlohmann/json.hpp>
#include <string>

#include "AEffectConfig.hpp"

namespace camshit::effects::color_scales {
class ColorScalesConfig : public AEffectConfig {
   public:
    ColorScalesConfig(int red, int green, int blue, bool disco = false)
        : red(red), green(green), blue(blue), disco(disco) {}
    ColorScalesConfig(const nlohmann::json& settings) : AEffectConfig(settings) {
        red = settings.value("red", 0);
        green = settings.value("green", 0);
        blue = settings.value("blue", 0);
        disco = settings.value("disco", false);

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
