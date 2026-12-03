#include "Border.hpp"

namespace camshit::effects::border {
void Border::applyEffectToRegion(unsigned char* frame_data, size_t height, size_t width) {
    cv::Mat img(static_cast<int>(height), static_cast<int>(width), CV_8UC3, frame_data);

    const int t = _config.getThickness();
    cv::rectangle(img,
                  cv::Rect(t / 2, t / 2, img.cols - t, img.rows - t),
                  cv::Scalar(_config.getRed(), _config.getGreen(), _config.getBlue()),
                  t);
}
}  // namespace camshit::effects::border
