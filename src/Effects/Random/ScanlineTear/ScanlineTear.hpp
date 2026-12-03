/*
** EPITECH PROJECT, 2025
** Wtf-is-a-working-cam
** File description:
** ScanlineTear
*/

#pragma once

#include "AEffect.hpp"
#include "ScanlineTearConfig.hpp"

namespace camshit::effects::random::scanlineTear {
class ScanlineTear : public AEffect {
   public:
    ScanlineTear() = default;
    ScanlineTear(const nlohmann::json& settings)
        : AEffect(settings), _config(settings) {}
    ~ScanlineTear() override = default;

    void applyEffectToRegion(unsigned char* frame_data, size_t height, size_t width) override;

   private:
    ScanlineTearConfig _config;
};
}  // namespace camshit::effects::random::scanlineTear
