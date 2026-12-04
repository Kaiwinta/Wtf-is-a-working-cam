/*
** EPITECH PROJECT, 2025
** Wtf-is-a-working-cam
** File description:
** VerticalConfig
*/

#pragma once
#include <nlohmann/json.hpp>
#include <string>

#include "AEffectConfig.hpp"
#include "ReverseConfig.hpp"

namespace camshit::effects::reverse::vertical {
class VerticalConfig : public AEffectConfig {
   public:
    /**
     * @brief Constructs a VerticalConfig object using the provided ReverseConfig.
     * this is due to the fact that the vertical effect can be a part of the reverse effect, and the reverse effect can be configured with a ReverseConfig.
     */
    VerticalConfig(ReverseConfig config) : AEffectConfig(config.getRunFreq()) {}
    VerticalConfig(const nlohmann::json& settings) : AEffectConfig(settings) {
    }
    ~VerticalConfig() = default;
};
}  // namespace camshit::effects::reverse::vertical
