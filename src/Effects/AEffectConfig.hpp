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
        }
        virtual int getRunFreq() const override { return _runFreq; }
    protected:
        int _runFreq = 100;
    };
}