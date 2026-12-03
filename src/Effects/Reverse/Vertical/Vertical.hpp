/*
** EPITECH PROJECT, 2025
** Wtf-is-a-working-cam
** File description:
** Vertical
*/

#pragma once

#include "AEffect.hpp"
#include "VerticalConfig.hpp"

namespace camshit::effects::reverse::vertical {

class Vertical : public AEffect {
   public:
    Vertical() = default;
    Vertical(VerticalConfig config) : AEffect(config) {}
    ~Vertical() override = default;

    void applyEffectToRegion(unsigned char* frame_data, size_t height, size_t width) override;
};
}  // namespace camshit::effects::reverse::vertical
