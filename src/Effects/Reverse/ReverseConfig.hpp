/*
** EPITECH PROJECT, 2025
** Wtf-is-a-working-cam
** File description:
** ReverseConfig
*/

#pragma once
#include <nlohmann/json.hpp>
#include <string>

#include "AEffectConfig.hpp"
#include "EnumPlan.hpp"

namespace camshit::effects::reverse {
class ReverseConfig : public AEffectConfig {
   public:
    ReverseConfig(const nlohmann::json& settings) : AEffectConfig(settings) {
        const std::string direction = settings.value("direction", std::string{});
        if (direction == "horizontal")
            plan = camEnum::EnumPlan::HORIZONTAL;
        else if (direction == "vertical")
            plan = camEnum::EnumPlan::VERTICAL;
        else
            plan = camEnum::EnumPlan::NONE;
    }
    ~ReverseConfig() = default;

    camEnum::EnumPlan plan = camEnum::EnumPlan::NONE;
};
}  // namespace camshit::effects::reverse
