/*
** EPITECH PROJECT, 2025
** Wtf-is-a-working-cam
** File description:
** AEffectConfig
*/

#pragma once

#include <cstddef>

#include "EnumPart.hpp"
#include "IEffectConfig.hpp"
#include "ParamUtils.hpp"

namespace camshit::effects {
class AEffectConfig : public IEffectConfig {
   public:
    AEffectConfig(int runFreq = 100) : _runFreq(runFreq) {}
    AEffectConfig(const std::string& params) {
        _runFreq = parser::utils::ParamUtils::getParamValueOrDefault<int>(params, "runFreq", 100, [](const std::string& str) {
            return std::stoi(str);
        });
        _effectHeight = parser::utils::ParamUtils::getParamValueOrDefault<int>(params, "effectHeight", -1, [](const std::string& str) {
            return std::stoi(str);
        });
        _effectWidth = parser::utils::ParamUtils::getParamValueOrDefault<int>(params, "effectWidth", -1, [](const std::string& str) {
            return std::stoi(str);
        });
        _effectX = parser::utils::ParamUtils::getParamValueOrDefault<int>(params, "effectX", 0, [](const std::string& str) {
            return std::stoi(str);
        });
        _effectY = parser::utils::ParamUtils::getParamValueOrDefault<int>(params, "effectY", 0, [](const std::string& str) {
            return std::stoi(str);
        });

        std::string partParam = parser::utils::ParamUtils::getParamValueOrDefault<std::string>(params, "effectPart", "", [](const std::string& str) {
            return str;
        });

        if (partParam == "face" || partParam == "FACE") {
            _part = camEnum::EnumPart::FACE;
        } else if (partParam == "!face" || partParam == "!FACE") {
            _part = camEnum::EnumPart::REVERSE_FACE;
        } else if (partParam == "BACKGROUND" || partParam == "background") {
            _part = camEnum::EnumPart::BACKGROUND;
        } else {
            _part = camEnum::EnumPart::NONE;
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

   protected:
    int _runFreq = 100;
    int _effectHeight = -1;
    int _effectWidth = -1;
    int _effectX = 0;
    int _effectY = 0;
    camEnum::EnumPart _part = camEnum::EnumPart::NONE;
};
}  // namespace camshit::effects
