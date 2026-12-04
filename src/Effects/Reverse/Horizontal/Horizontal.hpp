/*
** EPITECH PROJECT, 2025
** Wtf-is-a-working-cam
** File description:
** Horizontal
*/

#pragma once

#include "AEffect.hpp"
#include "HorizontalConfig.hpp"

namespace camshit::effects::reverse::horizontal {

class Horizontal : public AEffect {
   public:
    Horizontal() = default;
    Horizontal(HorizontalConfig config) : AEffect(config) {}
    ~Horizontal() override = default;

    void applyEffectToRegion(unsigned char* frame_data, size_t height, size_t width) override;
};
}  // namespace camshit::effects::reverse::horizontal
