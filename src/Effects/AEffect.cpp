/*
** EPITECH PROJECT, 2025
** Wtf-is-a-working-cam
** File description:
** AEffect
*/

#include "AEffect.hpp"

namespace camshit::effects {
bool AEffect::shouldRunEffect() {
    if (_runFreq <= 0 || isActive() == false) {
        return false;
    }
    int randomValue = rand() % 100;
    return randomValue < _runFreq;
}

void AEffect::applyEffect(unsigned char* frame_data, size_t height, size_t width) {
    if (!frame_data || height == 0 || width == 0)
        return;
    if (height > static_cast<size_t>(std::numeric_limits<int>::max()) || width > static_cast<size_t>(std::numeric_limits<int>::max()))
        throw std::length_error("Frame dimensions exceed OpenCV's supported range");

    if (_config.getEffectPart() == camEnum::EnumPart::NONE) {
        computeAndApplyEffectToRegion(frame_data, height, width);
    } else {
        computeAndApplyEffectToBodyRegion(frame_data, height, width);
    }
}

void AEffect::computeAndApplyEffectToRegion(unsigned char* frame_data, size_t height, size_t width) {
    // Camera frame
    const int frameHeight = static_cast<int>(height);
    const int frameWidth = static_cast<int>(width);
    // Effect region
    const int effectHeight = _config.getEffectHeight();
    const int effectWidth = _config.getEffectWidth();
    // Calculate the region to apply the effect
    const int partHeight = effectHeight > 0 ? std::min(frameHeight, effectHeight) : frameHeight;
    const int partWidth = effectWidth > 0 ? std::min(frameWidth, effectWidth) : frameWidth;

    // Cut the region from the frame
    const cv::Rect part(_config.getEffectX(), _config.getEffectY(), partWidth, partHeight);

    cv::Mat frame(frameHeight, frameWidth, CV_8UC3, frame_data);
    cv::Mat region = frame(part).clone();

    // Apply the effect to the region
    applyEffectToRegion(region.data, static_cast<size_t>(region.rows), static_cast<size_t>(region.cols));
    region.copyTo(frame(part));
}

void AEffect::computeAndApplyEffectToBodyRegion(unsigned char* frame_data, size_t height, size_t width) {
    cv::Mat frame(static_cast<int>(height), static_cast<int>(width), CV_8UC3, frame_data);
    cv::Rect part;

    if (_config.getEffectPart() == camEnum::EnumPart::FACE || _config.getEffectPart() == camEnum::EnumPart::REVERSE_FACE) {
        part = tracker::FaceTracker::instance().detect(frame);
    } else if (_config.getEffectPart() == camEnum::EnumPart::BACKGROUND) {
        return;  // mask-based path, not done yet
    } else {
        return;
    }

    part &= cv::Rect(0, 0, frame.cols, frame.rows);
    if (part.empty())
        return;

    if (_config.getEffectPart() == camEnum::EnumPart::REVERSE_FACE) {
        cv::Mat mask(frame.size(), CV_8UC1, cv::Scalar(255));
        cv::rectangle(mask, part, cv::Scalar(0), cv::FILLED);
        cv::Mat background;
        frame.copyTo(background, mask);
        applyEffectToRegion(background.data, background.rows, background.cols);
        background.copyTo(frame, mask);
        return;
    }
    cv::Mat region = frame(part).clone();
    applyEffectToRegion(region.data, region.rows, region.cols);
    region.copyTo(frame(part));
}
}  // namespace camshit::effects
