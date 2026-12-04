#include "Blur.hpp"

namespace camshit::effects::blur {
void Blur::applyEffectToRegion(unsigned char* frame_data, size_t height, size_t width) {
    cv::Mat img(static_cast<int>(height), static_cast<int>(width), CV_8UC3, frame_data);

    cv::blur(img, img, cv::Size(10, 10));
}
}  // namespace camshit::effects::blur
