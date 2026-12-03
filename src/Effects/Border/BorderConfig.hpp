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

namespace camshit::effects::border {
class BorderConfig : public AEffectConfig {
   public:
    BorderConfig(const nlohmann::json& settings) : AEffectConfig(settings) {
        red = settings.value("red", 0);
        green = settings.value("green", 0);
        blue = settings.value("blue", 0);
        thickness = settings.value("thickness", 5);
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
