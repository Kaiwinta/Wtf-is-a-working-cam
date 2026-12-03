/*
** EPITECH PROJECT, 2025
** Wtf-is-a-working-cam
** File description:
** AEffect
*/

#pragma once

#include "IEffect.hpp"
#include "EnumPlan.hpp"
#include "AEffectConfig.hpp"

#include <string>
#include <iostream>
#include <opencv2/core.hpp>
#include <algorithm>
#include <limits>
#include <stdexcept>

namespace camshit::effects {

    class AEffect : public IEffect {
    public:
        AEffect()
            : _isActive(false), _config(AEffectConfig()), _runFreq(_config.getRunFreq()) {}
        AEffect(const AEffectConfig& config)
            : _isActive(false), _config(config), _runFreq(_config.getRunFreq()) {}
        AEffect(const std::string& params)
            : _isActive(false), _config(AEffectConfig(params)), _runFreq(_config.getRunFreq()) {}
        virtual ~AEffect() = default;
        virtual bool isActive() const override { return _isActive; }
        virtual bool shouldRunEffect() override {
            if (_runFreq <= 0 || isActive() == false) {
                return false;
            }
            int randomValue = rand() % 100;
            return randomValue < _runFreq;
        }
        void applyEffect(unsigned char* frame_data, size_t height, size_t width) final override {
            if (!frame_data || height == 0 || width == 0)
                return;
            if (height > static_cast<size_t>(std::numeric_limits<int>::max())
                || width > static_cast<size_t>(std::numeric_limits<int>::max()))
                throw std::length_error("Frame dimensions exceed OpenCV's supported range");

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
        virtual void toggle() override { _isActive = !_isActive; }
    protected:
        virtual void applyEffectToRegion(unsigned char* frame_data, size_t height, size_t width) = 0;
        bool _isActive = false;
        AEffectConfig _config;
        int _runFreq = 100;     // % of frames to run the effect on 100 = every frame, 50 = half the frames, 0 = never
    };

}