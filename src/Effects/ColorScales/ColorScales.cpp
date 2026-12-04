/*
** EPITECH PROJECT, 2025
** Wtf-is-a-working-cam
** File description:
** ColorScales
*/

#include "ColorScales.hpp"

#include <cstdlib>

namespace camshit::effects::color_scales {
void ColorScales::applyEffectToRegion(unsigned char* frame_data, size_t height, size_t width) {
    int red = _config.getRed();
    int blue = _config.getBlue();
    int green = _config.getGreen();
    if (_config.getDisco()) {
        blue = rand() % 256;
        green = rand() % 256;
        red = rand() % 256;
    }
    size_t row_size = width * 3;

    for (size_t i = 0; i < height; ++i) {
        for (size_t j = 0; j < row_size; j += 3) {
            size_t Y = 0.299 * frame_data[i * row_size + j] + 0.587 * frame_data[i * row_size + j + 1] + 0.114 * frame_data[i * row_size + j + 2];

            frame_data[i * row_size + j] = Y * red / 255;
            frame_data[i * row_size + j + 1] = Y * green / 255;
            frame_data[i * row_size + j + 2] = Y * blue / 255;
        }
    }
}
}  // namespace camshit::effects::color_scales
