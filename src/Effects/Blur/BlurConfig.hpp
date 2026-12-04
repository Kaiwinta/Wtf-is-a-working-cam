/*
** EPITECH PROJECT, 2025
** Wtf-is-a-working-cam
** File description:
** ColorScalesConfig
*/

#pragma once
#include <nlohmann/json.hpp>

#include "AEffectConfig.hpp"

namespace camshit::effects::blur {
class BlurConfig : public AEffectConfig {
   public:
    BlurConfig(const nlohmann::json& settings) : AEffectConfig(settings) {
    }
    ~BlurConfig() = default;

   private:
};
}  // namespace camshit::effects::blur
