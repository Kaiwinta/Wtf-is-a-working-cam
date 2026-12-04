#pragma once
#include <opencv2/core.hpp>

namespace camshit::tracker {
class ITracker {
   public:
    virtual ~ITracker() = default;
    /**
     * @brief Detects the region of interest in the given image
     * @param bgr The input image
     * @return The region to affect (empty Rect if nothing found)
     */
    virtual cv::Rect detect(const cv::Mat& bgr) = 0;
};
}  // namespace camshit::tracker
