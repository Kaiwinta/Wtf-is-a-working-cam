/*
** EPITECH PROJECT, 2025
** Wtf-is-a-working-cam
** File description:
** ColorScales
*/

#pragma once

#include "AEffect.hpp"
#include "ColorScalesConfig.hpp"

#include <array>

namespace camshit::effects::color_scales {
    class ColorScales : public AEffect {
        public:
            ColorScales(int red, int green, int blue, bool disco = false) : AEffect(), _config(red, green, blue, disco) {}
            ColorScales(std::string params) : AEffect(params), _config(params) {}
            ~ColorScales() = default;

            void applyEffectToRegion(unsigned char* frame_data, size_t height, size_t width) override;
        private:
            ColorScalesConfig _config;
    };
}