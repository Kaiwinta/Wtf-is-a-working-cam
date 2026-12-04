/*
** EPITECH PROJECT, 2025
** Wtf-is-a-working-cam
** File description:
** Border
*/

#pragma once

#include <array>
#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/objdetect.hpp>

#include "AEffect.hpp"
#include "BorderConfig.hpp"

namespace camshit::effects::border {
class Border : public AEffect {
   public:
    Border(const nlohmann::json& settings) : AEffect(settings), _config(settings) {}
    ~Border() = default;

    void applyEffectToRegion(unsigned char* frame_data, size_t height, size_t width) override;

   private:
    BorderConfig _config;
};
}  // namespace camshit::effects::border
