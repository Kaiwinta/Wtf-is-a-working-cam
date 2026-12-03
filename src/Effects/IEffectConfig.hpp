/*
** EPITECH PROJECT, 2025
** Wtf-is-a-working-cam
** File description:
** IEffectConfig
*/

#pragma once

#include <cstddef>

namespace camshit::effects {
    class IEffectConfig {
    public:
        virtual int getRunFreq() const = 0;
        virtual int getEffectHeight() const = 0;
        virtual int getEffectWidth() const = 0;
        virtual int getEffectX() const = 0;
        virtual int getEffectY() const = 0;
    };
}