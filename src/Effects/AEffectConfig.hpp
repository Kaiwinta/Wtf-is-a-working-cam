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
        /*
         * @brief Get the x-coordinate of the effect region
         * @return The x-coordinate of the effect region
         */
        virtual int getEffectX() const override { return _effectX; }
        /*
         * @brief Get the y-coordinate of the effect region
         * @return The y-coordinate of the effect region
         */
        virtual int getEffectY() const override { return _effectY; }
    protected:
        int _runFreq = 100;
        int _effectHeight = -1;
        int _effectWidth = -1;
        int _effectX = 0;
        int _effectY = 0;
    };
}