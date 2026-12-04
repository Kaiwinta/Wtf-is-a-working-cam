/*
** EPITECH PROJECT, 2025
** Wtf-is-a-working-cam
** File description:
** AEffect
*/

#pragma once

#include <algorithm>
#include <functional>
#include <iostream>
#include <limits>
#include <memory>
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
    using EffectFactory = std::function<std::shared_ptr<IEffect>(
        const std::string&, const nlohmann::json&)>;

    AEffect()
        : _isActive(false), _config(AEffectConfig()) {}

    AEffect(const AEffectConfig& config)
        : _isActive(false), _config(config) {}

    AEffect(const nlohmann::json& settings)
        : _isActive(false), _config(AEffectConfig(settings)) {}

    virtual ~AEffect() = default;

    virtual bool isActive() const override { return _isActive; }
    virtual bool canRun() override;

    void applyEffect(unsigned char* frame_data, size_t height, size_t width) final override;
    virtual void toggle() override { _isActive = !_isActive; }
    void loadRunElse(const EffectFactory& factory);

   protected:
    virtual bool _shouldRunEffect();
    virtual void _computeAndApplyEffectToRegion(unsigned char* frame_data, size_t height, size_t width);
    virtual void _computeAndApplyEffectToBodyRegion(unsigned char* frame_data, size_t height, size_t width);
    virtual void applyEffectToRegion(unsigned char* frame_data, size_t height, size_t width) = 0;
    bool _isActive = false;
    AEffectConfig _config;

    /*
    ** Effect called when the current effect is not running
    ** Can be setup using the **runElse** setting
    */
    std::shared_ptr<IEffect> _runElseEffect;
};

}  // namespace camshit::effects
