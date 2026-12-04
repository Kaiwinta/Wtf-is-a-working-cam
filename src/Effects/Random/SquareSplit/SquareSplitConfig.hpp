/*
** EPITECH PROJECT, 2025
** Wtf-is-a-working-cam
** File description:
** SquareSplitConfig
*/

#pragma once

#include <nlohmann/json.hpp>
#include <string>

#include "AEffectConfig.hpp"

namespace camshit::effects::random::squareSplit {
class SquareSplitConfig : public AEffectConfig {
   public:
    SquareSplitConfig(unsigned int width, unsigned int height) : nbWidthRectangles(width), nbHeightRectangles(height) {}
    SquareSplitConfig(const nlohmann::json& settings) : AEffectConfig(settings) {
        nbWidthRectangles = settings.value("width", 1u);
        nbHeightRectangles = settings.value("height", 1u);
        nbHeightRectangles = std::max(1u, nbHeightRectangles);
        nbWidthRectangles = std::max(1u, nbWidthRectangles);
    }
    ~SquareSplitConfig() = default;

    unsigned int nbWidthRectangles = 1;
    unsigned int nbHeightRectangles = 1;
};
}  // namespace camshit::effects::random::squareSplit
