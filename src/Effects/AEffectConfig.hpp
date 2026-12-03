/*
** EPITECH PROJECT, 2025
** Wtf-is-a-working-cam
** File description:
** AEffectConfig
*/

#pragma once

#include "IEffectConfig.hpp"
#include "ParamUtils.hpp"
#include <cstddef>

namespace camshit::effects {
    class AEffectConfig : public IEffectConfig {
    public:
        AEffectConfig(int runFreq = 100): _runFreq(runFreq) {}
        AEffectConfig(const std::string& params){
            _runFreq = parser::utils::ParamUtils::getParamValueOrDefault<int>(params, "runFreq", 100, [](const std::string& str) {
                return std::stoi(str);
            });
            _effectHeight = parser::utils::ParamUtils::getParamValueOrDefault<int>(params, "effectHeight", 100, [](const std::string& str) {
                return std::stoi(str);
            });
            _effectWidth = parser::utils::ParamUtils::getParamValueOrDefault<int>(params, "effectWidth", 100, [](const std::string& str) {
                return std::stoi(str);
            });
            _effectX = parser::utils::ParamUtils::getParamValueOrDefault<int>(params, "effectX", 0, [](const std::string& str) {
                return std::stoi(str);
            });
            _effectY = parser::utils::ParamUtils::getParamValueOrDefault<int>(params, "effectY", 0, [](const std::string& str) {
                return std::stoi(str);
            });
        }
        virtual int getRunFreq() const override { return _runFreq; }
        virtual int getEffectHeight() const override { return _effectHeight; }
        virtual int getEffectWidth() const override { return _effectWidth; }
        virtual int getEffectX() const override { return _effectX; }
        virtual int getEffectY() const override { return _effectY; }
    protected:
        int _runFreq = 100;
        int _effectHeight = 100;
        int _effectWidth = 100;
        int _effectX = 0;
        int _effectY = 0;
    };
}