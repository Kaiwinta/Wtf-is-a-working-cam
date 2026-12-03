#pragma once

#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/objdetect.hpp>

#include "ITracker.hpp"

namespace camshit::tracker {
class FaceTracker : public ITracker {
   public:
    static FaceTracker& instance();

    cv::Rect detect(const cv::Mat& bgr) override;

   private:
    FaceTracker() = default;
    cv::Ptr<cv::FaceDetectorYN> _det;
    cv::Rect _last;
    int _counter = 0;
    int _missed = 0;
    bool _initFailed = false;
    static constexpr int DETECT_INTERVAL = 5;  // detect every N calls
    static constexpr int MAX_MISSED = 10;      // drop the cache after N misses
    static constexpr int DETECT_WIDTH = 320;
};

}  // namespace camshit::tracker
