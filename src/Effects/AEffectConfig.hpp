/*
** EPITECH PROJECT, 2025
** Wtf-is-a-working-cam
** File description:
** AEffectConfig
*/

#pragma once

#include <cstddef>
#include <nlohmann/json.hpp>
#include <stdexcept>

#include "EnumPart.hpp"
#include "IEffectConfig.hpp"

namespace camshit::effects {
class AEffectConfig : public IEffectConfig {
   public:
    AEffectConfig(int runFreq = 100) : _runFreq(runFreq) {}
    AEffectConfig(const nlohmann::json& settings) {
        _runFreq = settings.value("runFreq", 100);
        _effectHeight = settings.value("effectHeight", -1);
        _effectWidth = settings.value("effectWidth", -1);
        _effectX = settings.value("effectX", 0);
        _effectY = settings.value("effectY", 0);
        const std::string partParam = settings.value("effectPart", std::string{});

        if (partParam == "face" || partParam == "FACE") {
            _part = camEnum::EnumPart::FACE;
        } else if (partParam == "!face" || partParam == "!FACE") {
            _part = camEnum::EnumPart::REVERSE_FACE;
        } else if (partParam == "BACKGROUND" || partParam == "background") {
            _part = camEnum::EnumPart::BACKGROUND;
        } else {
            _part = camEnum::EnumPart::NONE;
        }

        if (settings.contains("runElse")) {
            const auto& runElse = settings["runElse"];
            if (!runElse.is_object() || !runElse.contains("name") ||
                !runElse["name"].is_string()) {
                throw std::invalid_argument(
                    "'runElse' must be an object with a string 'name'.");
            }
            if (!runElse.value("settings", nlohmann::json::object()).is_object()) {
                throw std::invalid_argument(
                    "'runElse.settings' must be an object.");
            }
            _runElseSettings = runElse;
        }
    }

    virtual int getRunFreq() const override { return _runFreq; }
    /*
     * @brief Get the height of the effect region
     * @return The height of the effect region
     *
     * -1 means the effect will be applied to the whole frame height
     */
    virtual int getEffectHeight() const override { return _effectHeight; }
    /*
     * @brief Get the width of the effect region
     * @return The width of the effect region
     *
     * -1 means the effect will be applied to the whole frame width
     */
    virtual int getEffectWidth() const override { return _effectWidth; }

    virtual int getEffectX() const override { return _effectX; }
    virtual int getEffectY() const override { return _effectY; }
    virtual camEnum::EnumPart getEffectPart() const override { return _part; }
    bool hasRunElse() const { return !_runElseSettings.is_null(); }
    const nlohmann::json& getRunElseSettings() const { return _runElseSettings; }

   protected:
    int _runFreq = 100;
    int _effectHeight = -1;
    int _effectWidth = -1;
    int _effectX = 0;
    int _effectY = 0;
    camEnum::EnumPart _part = camEnum::EnumPart::NONE;
    nlohmann::json _runElseSettings;
};
}  // namespace camshit::effects
