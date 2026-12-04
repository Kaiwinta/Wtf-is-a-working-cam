/*
** EPITECH PROJECT, 2025
** Wtf-is-a-working-cam
** File description:
** IEffect
*/

#pragma once

#include <cstddef>

namespace camshit::effects {
class IEffect {
   public:
    virtual void applyEffect(unsigned char* frame_data, size_t height, size_t width) = 0;
    /**
     * @brief Checks if the effect is currently active.
     * @return true if the effect is active, false otherwise.
     */
    virtual bool isActive() const = 0;
    /**
     * @brief Determines whether the effect can be run this frame (just checking active and valid runFreq).
     * @return true if the effect should run, false otherwise.
     */
    virtual bool canRun() = 0;
    virtual void toggle() = 0;
};
}  // namespace camshit::effects
