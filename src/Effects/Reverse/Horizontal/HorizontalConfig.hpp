/*
** EPITECH PROJECT, 2025
** Wtf-is-a-working-cam
** File description:
** HorizontalConfig
*/

#pragma once
#include <nlohmann/json.hpp>
#include <string>

#include "AEffectConfig.hpp"
#include "ReverseConfig.hpp"

namespace camshit::effects::reverse::horizontal {
class HorizontalConfig : public AEffectConfig {
   public:
    /**
     * @brief Constructs a HorizontalConfig object using the provided ReverseConfig.
     * this is due to the fact that the horizontal effect can be a part of the reverse effect, and the reverse effect can be configured with a ReverseConfig.
     */
    HorizontalConfig(ReverseConfig config) : AEffectConfig(config.getRunFreq()) {}
    HorizontalConfig(const nlohmann::json& settings) : AEffectConfig(settings) {}
    ~HorizontalConfig() = default;
};
}  // namespace camshit::effects::reverse::horizontal
