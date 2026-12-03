/*
** EPITECH PROJECT, 2025
** Wtf-is-a-working-cam
** File description:
** ScanlineTear
*/

#include "ScanlineTear.hpp"

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <vector>

namespace camshit::effects::random::scanlineTear {
    void ScanlineTear::applyEffectToRegion(unsigned char* frame_data, size_t height, size_t width) {
        if (!frame_data || height == 0 || width == 0 || _config.intensity == 0)
            return;

        const size_t rowSize = width * 3;
        const size_t bandHeight = static_cast<size_t>(_config.bandHeight);
        const size_t maxOffset = std::min(static_cast<size_t>(_config.maxOffset), width - 1);
        const size_t rgbOffset = std::min(static_cast<size_t>(_config.rgbOffset), width - 1);
        const long long rowWidth = static_cast<long long>(width);
        std::vector<unsigned char> originalRow(rowSize);
        const auto wrapX = [rowWidth](long long index) {
            index %= rowWidth;
            if (index < 0)
                index += rowWidth;
            return static_cast<size_t>(index);
        };

        for (size_t bandStart = 0; bandStart < height;) {
            const size_t currentBandStart = bandStart;
            const size_t bandEnd = bandStart + std::min(bandHeight, height - bandStart);
            bandStart = bandEnd;
            if (std::rand() % 100 >= _config.intensity)
                continue;

            const long long offsetRange = static_cast<long long>(maxOffset) * 2 + 1;
            const long long shift = static_cast<long long>(std::rand()) % offsetRange
                - static_cast<long long>(maxOffset);
            const size_t channelOffset = rgbOffset;

            for (size_t y = currentBandStart; y < bandEnd; ++y) {
                unsigned char* row = frame_data + y * rowSize;
                std::memcpy(originalRow.data(), row, rowSize);

                for (size_t x = 0; x < width; ++x) {
                    const long long baseX = static_cast<long long>(x) - shift;
                    const size_t redX = wrapX(baseX + static_cast<long long>(channelOffset));
                    const size_t greenX = wrapX(baseX);
                    const size_t blueX = wrapX(baseX - static_cast<long long>(channelOffset));

                    row[x * 3] = originalRow[redX * 3];
                    row[x * 3 + 1] = originalRow[greenX * 3 + 1];
                    row[x * 3 + 2] = originalRow[blueX * 3 + 2];
                }
            }
        }
    }
}
