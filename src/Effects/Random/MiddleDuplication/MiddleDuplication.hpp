/*
** EPITECH PROJECT, 2025
** Wtf-is-a-working-cam
** File description:
** MiddleDuplication
*/

#pragma once

#include "AEffect.hpp"
#include "MiddleDuplicationConfig.hpp"

namespace camshit::effects::random::middleDuplication {

class MiddleDuplication : public AEffect {
   public:
    MiddleDuplication(const nlohmann::json& settings) : AEffect(settings), _config(settings) {}
    MiddleDuplication(MiddleDuplicationConfig config) : AEffect(config), _config(config) {}
    ~MiddleDuplication() override = default;

    void applyEffectToRegion(unsigned char* frame_data, size_t height, size_t width) override;

   private:
    MiddleDuplicationConfig _config;
};
}  // namespace camshit::effects::random::middleDuplication
