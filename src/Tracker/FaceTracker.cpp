#include "FaceTracker.hpp"

#include <iostream>

namespace camshit::tracker {

FaceTracker& FaceTracker::instance() {
    static FaceTracker tracker;
    return tracker;
}

cv::Rect FaceTracker::detect(const cv::Mat& bgr) {
    if (_initFailed || bgr.empty())
        return {};

    if (!_det) {
        try {
            _det = cv::FaceDetectorYN::create(
                "models/face_detection_yunet_2023mar.onnx", "", cv::Size(DETECT_WIDTH, DETECT_WIDTH), 0.7f, 0.3f, 50);
        } catch (const cv::Exception& e) {
            std::cerr << "FaceTracker: cannot load model: " << e.what() << std::endl;
            _initFailed = true;
            return {};
        }
    }

    if (_counter++ % DETECT_INTERVAL != 0)
        return _last;

    const float scale = std::min(1.0f, static_cast<float>(DETECT_WIDTH) / bgr.cols);
    cv::Mat small;
    cv::resize(bgr, small, cv::Size(), scale, scale);
    _det->setInputSize(small.size());

    cv::Mat faces;
    _det->detect(small, faces);  // rows: x, y, w, h, 10 landmark values, score

    if (faces.rows > 0) {
        int best = 0;
        float bestArea = 0.f;
        for (int i = 0; i < faces.rows; ++i) {
            const float area = faces.at<float>(i, 2) * faces.at<float>(i, 3);
            if (area > bestArea) {
                bestArea = area;
                best = i;
            }
        }
        cv::Rect2f f(faces.at<float>(best, 0) / scale, faces.at<float>(best, 1) / scale, faces.at<float>(best, 2) / scale, faces.at<float>(best, 3) / scale);

        // pad by 20% so the effect covers the whole head
        const float padX = f.width * 0.2f, padY = f.height * 0.2f;
        cv::Rect r(static_cast<int>(f.x - padX), static_cast<int>(f.y - padY), static_cast<int>(f.width + 2 * padX), static_cast<int>(f.height + 2 * padY));
        r &= cv::Rect(0, 0, bgr.cols, bgr.rows);
        _last = r;
        _missed = 0;
    } else if (++_missed > MAX_MISSED) {
        _last = cv::Rect();
    }
    return _last;
}

}  // namespace camshit::tracker
