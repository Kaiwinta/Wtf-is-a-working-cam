/*
** EPITECH PROJECT, 2025
** Wtf-is-a-working-cam
** File description:
** AEffect
*/

#pragma once

#include "IEffect.hpp"
#include "EnumPlan.hpp"
#include "AEffectConfig.hpp"

#include <vector>
#include <string>
#include <iostream>

namespace camshit::effects {

    class AEffect : public IEffect {
    public:
        AEffect()
            : _isActive(false), _config(AEffectConfig()), _runFreq(_config.getRunFreq()) {}
        AEffect(const AEffectConfig& config)
            : _isActive(false), _config(config), _runFreq(_config.getRunFreq()) {}
        AEffect(const std::string& params)
            : _isActive(false), _config(AEffectConfig(params)), _runFreq(_config.getRunFreq()) {}
        virtual ~AEffect() = default;
        virtual bool isActive() const override { return _isActive; }
        virtual bool shouldRunEffect() override {
            if (_runFreq <= 0 || isActive() == false) {
                return false;
            }
            int randomValue = rand() % 100;
            return randomValue > (100 - _runFreq);
        }
        virtual void applyEffect(unsigned char* frame_data, size_t height, size_t width) override = 0;
        virtual void toggle() override { _isActive = !_isActive; }
    protected:
        bool _isActive = false;
        AEffectConfig _config;
        int _runFreq = 100;     // % of frames to run the effect on 100 = every frame, 50 = half the frames, 0 = never
    };

}