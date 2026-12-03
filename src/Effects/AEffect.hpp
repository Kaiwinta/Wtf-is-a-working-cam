/*
** EPITECH PROJECT, 2025
** Wtf-is-a-working-cam
** File description:
** AEffect
*/

#pragma once

#include <algorithm>
#include <iostream>
#include <limits>
#include <nlohmann/json.hpp>
#include <opencv2/core.hpp>
#include <stdexcept>
#include <string>

#include "AEffectConfig.hpp"
#include "EnumPlan.hpp"
#include "IEffect.hpp"
#include "Tracker/FaceTracker.hpp"
#include "Tracker/ITracker.hpp"

namespace camshit::effects {

class AEffect : public IEffect {
   public:
    AEffect()
        : _isActive(false), _config(AEffectConfig()), _runFreq(_config.getRunFreq()) {}
    AEffect(const AEffectConfig& config)
        : _isActive(false), _config(config), _runFreq(_config.getRunFreq()) {}
    AEffect(const nlohmann::json& settings)
        : _isActive(false), _config(AEffectConfig(settings)), _runFreq(_config.getRunFreq()) {}
    virtual ~AEffect() = default;
    virtual bool isActive() const override { return _isActive; }
    virtual bool shouldRunEffect() override;
    void applyEffect(unsigned char* frame_data, size_t height, size_t width) final override;
    virtual void toggle() override { _isActive = !_isActive; }

   protected:
    virtual void computeAndApplyEffectToRegion(unsigned char* frame_data, size_t height, size_t width);
    virtual void computeAndApplyEffectToBodyRegion(unsigned char* frame_data, size_t height, size_t width);
    virtual void applyEffectToRegion(unsigned char* frame_data, size_t height, size_t width) = 0;
    bool _isActive = false;
    AEffectConfig _config;
    int _runFreq = 100;  // % of frames to run the effect on 100 = every frame, 50 = half the frames, 0 = never
};

}  // namespace camshit::effects
