/*
** EPITECH PROJECT, 2025
** Wtf-is-a-working-cam
** File description:
** Horizontal
*/

#include "Horizontal.hpp"

#include <algorithm>
#include <cstring>

namespace camshit::effects::reverse::horizontal {
void Horizontal::applyEffectToRegion(unsigned char* frame_data, size_t height, size_t width) {
    for (size_t i = 0; i < height; i++) {
        for (size_t j = 0; j < width / 2; j++) {
            size_t left_index = (i * width + j) * 3;
            size_t right_index = (i * width + (width - 1 - j)) * 3;

            std::swap(frame_data[left_index], frame_data[right_index]);
            std::swap(frame_data[left_index + 1], frame_data[right_index + 1]);
            std::swap(frame_data[left_index + 2], frame_data[right_index + 2]);
        }
    }
}
}  // namespace camshit::effects::reverse::horizontal
