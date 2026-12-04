/*
** EPITECH PROJECT, 2025
** Wtf-is-a-working-cam
** File description:
** ImageConfig
*/

#pragma once

#include <nlohmann/json.hpp>
#include <string>

#include "AEffectConfig.hpp"

namespace camshit::effects::texture::image {
class ImageConfig : public AEffectConfig {
   public:
    ImageConfig(int xOffset, int yOffset, std::string path)
        : xOffset(xOffset), yOffset(yOffset), path(path) {}
    ImageConfig(const nlohmann::json& settings) : AEffectConfig(settings) {
        xOffset = settings.value("x", 0);
        yOffset = settings.value("y", 0);
        path = settings.value("path", std::string{});
        gifFrameDelay = settings.value("frameDelay", 0);
    }
    ~ImageConfig() = default;

    int xOffset = 0;
    int yOffset = 0;
    int gifFrameDelay = 0;
    std::string path;
};
}  // namespace camshit::effects::texture::image
