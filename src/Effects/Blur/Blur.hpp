/*
** EPITECH PROJECT, 2025
** Wtf-is-a-working-cam
** File description:
** Blur
*/

#pragma once

#include <array>
#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/objdetect.hpp>

#include "AEffect.hpp"
#include "BlurConfig.hpp"

namespace camshit::effects::blur {
class Blur : public AEffect {
   public:
    Blur(const nlohmann::json& settings) : AEffect(settings), _config(settings) {}
    ~Blur() = default;

    void applyEffectToRegion(unsigned char* frame_data, size_t height, size_t width) override;

   private:
    BlurConfig _config;
};
}  // namespace camshit::effects::blur
