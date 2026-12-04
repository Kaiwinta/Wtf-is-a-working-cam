/*
** EPITECH PROJECT, 2025
** Wtf-is-a-working-cam
** File description:
** ColorScales
*/

#pragma once

#include <array>

#include "AEffect.hpp"
#include "ColorScalesConfig.hpp"

namespace camshit::effects::color_scales {
class ColorScales : public AEffect {
   public:
    ColorScales(const nlohmann::json& settings) : AEffect(settings), _config(settings) {}
    ~ColorScales() = default;

    void applyEffectToRegion(unsigned char* frame_data, size_t height, size_t width) override;

   private:
    ColorScalesConfig _config;
};
}  // namespace camshit::effects::color_scales
