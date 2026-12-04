/*
** EPITECH PROJECT, 2025
** Wtf-is-a-working-cam
** File description:
** Parser
*/

#pragma once

#include <SDL2/SDL.h>

#include <functional>
#include <memory>
#include <nlohmann/json.hpp>
#include <string>
#include <unordered_map>
#include <vector>

#include "AEffect.hpp"
#include "Blur.hpp"
#include "Border.hpp"
#include "ColorScales.hpp"
#include "FlyEffect.hpp"
#include "Horizontal.hpp"
#include "Image.hpp"
#include "MiddleDuplication.hpp"
#include "Reverse.hpp"
#include "ScanlineTear.hpp"
#include "SquareSplit.hpp"
#include "Vertical.hpp"

namespace camshit::parser {
class Parser {
   public:
    Parser(const std::string& configFilePath);
    ~Parser() = default;

    void parse();
    std::vector<std::vector<std::shared_ptr<effects::IEffect>>> getEffects() const {
        return _effects;
    }

    std::unordered_map<SDL_Keycode, size_t> getKeyEffectMap() const {
        return _keyEffectMap;
    }

   private:
    std::string _configFilePath;
    void addEffect(const std::function<std::shared_ptr<camshit::effects::IEffect>(const nlohmann::json&)>& createEffect, SDL_Keycode keyCode, const nlohmann::json& settings);
    std::shared_ptr<camshit::effects::IEffect> createConfiguredEffect(
        const std::string& name, const nlohmann::json& settings) const;
    std::shared_ptr<camshit::effects::IEffect> createEffectByName(
        const std::string& name, const nlohmann::json& settings) const;

    const std::unordered_map<std::string, SDL_KeyCode> eventMap{
        {"1", SDL_KeyCode::SDLK_1},
        {"2", SDL_KeyCode::SDLK_2},
        {"3", SDL_KeyCode::SDLK_3},
        {"4", SDL_KeyCode::SDLK_4},
        {"5", SDL_KeyCode::SDLK_5},
        {"6", SDL_KeyCode::SDLK_6},
        {"7", SDL_KeyCode::SDLK_7},
        {"8", SDL_KeyCode::SDLK_8},
        {"9", SDL_KeyCode::SDLK_9},
        {"0", SDL_KeyCode::SDLK_0},
        {"A", SDL_KeyCode::SDLK_a},
        {"B", SDL_KeyCode::SDLK_b},
        {"C", SDL_KeyCode::SDLK_c},
        {"D", SDL_KeyCode::SDLK_d},
        {"E", SDL_KeyCode::SDLK_e},
        {"F", SDL_KeyCode::SDLK_f},
        {"G", SDL_KeyCode::SDLK_g},
        {"H", SDL_KeyCode::SDLK_h},
        {"I", SDL_KeyCode::SDLK_i},
        {"J", SDL_KeyCode::SDLK_j},
        {"K", SDL_KeyCode::SDLK_k},
        {"L", SDL_KeyCode::SDLK_l},
        {"M", SDL_KeyCode::SDLK_m},
        {"N", SDL_KeyCode::SDLK_n},
        {"O", SDL_KeyCode::SDLK_o},
        {"P", SDL_KeyCode::SDLK_p},
        {"Q", SDL_KeyCode::SDLK_q},
        {"R", SDL_KeyCode::SDLK_r},
        {"S", SDL_KeyCode::SDLK_s},
        {"T", SDL_KeyCode::SDLK_t},
        {"U", SDL_KeyCode::SDLK_u},
        {"V", SDL_KeyCode::SDLK_v},
        {"W", SDL_KeyCode::SDLK_w},
        {"X", SDL_KeyCode::SDLK_x},
        {"Y", SDL_KeyCode::SDLK_y},
        {"Z", SDL_KeyCode::SDLK_z}};

    std::vector<std::vector<std::shared_ptr<camshit::effects::IEffect>>> _effects;

    const std::unordered_map<std::string, std::function<std::shared_ptr<camshit::effects::IEffect>(const nlohmann::json&)>> effectMap = {
        {"GrayScales", [](const nlohmann::json& s) { return std::make_shared<camshit::effects::color_scales::ColorScales>(getShortCutSettings(s, "GrayScales")); }},
        {"Disco", [](const nlohmann::json& s) { return std::make_shared<camshit::effects::color_scales::ColorScales>(getShortCutSettings(s, "Disco")); }},
        {"ColorScales", [](const nlohmann::json& settings) { return std::make_shared<camshit::effects::color_scales::ColorScales>(settings); }},
        {"MiddleDuplication", [](const nlohmann::json& settings) { return std::make_shared<camshit::effects::random::middleDuplication::MiddleDuplication>(settings); }},
        {"Vertical", [](const nlohmann::json& settings) { return std::make_shared<camshit::effects::reverse::vertical::Vertical>(settings); }},
        {"Reverse", [](const nlohmann::json& settings) { return std::make_shared<camshit::effects::reverse::Reverse>(camshit::effects::reverse::ReverseConfig(settings)); }},
        {"Horizontal", [](const nlohmann::json& settings) { return std::make_shared<camshit::effects::reverse::horizontal::Horizontal>(settings); }},
        {"FlyEffect", [](const nlohmann::json& settings) { return std::make_shared<camshit::effects::random::flyEffect::FlyEffect>(settings); }},
        {"SquareSplit", [](const nlohmann::json& settings) { return std::make_shared<camshit::effects::random::squareSplit::SquareSplit>(settings); }},
        {"ScanlineTear", [](const nlohmann::json& settings) { return std::make_shared<camshit::effects::random::scanlineTear::ScanlineTear>(settings); }},
        {"Blur", [](const nlohmann::json& settings) { return std::make_shared<camshit::effects::blur::Blur>(settings); }},
        {"Image", [](const nlohmann::json& settings) { return std::make_shared<camshit::effects::texture::image::Image>(settings); }},
        {"Border", [](const nlohmann::json& settings) { return std::make_shared<camshit::effects::border::Border>(settings); }}};

    static nlohmann::json withDefaults(const nlohmann::json& settings,
                                       const nlohmann::json& defaults) {
        nlohmann::json result = defaults;
        if (settings.is_object())
            result.update(settings);  // user values can override the defaults
        return result;
    }

    static nlohmann::json getShortCutSettings(const nlohmann::json& settings,
                                              const std::string& effectName) {
        if (effectName == "GrayScales")
            return withDefaults(settings, {{"red", 125}, {"green", 125}, {"blue", 125}, {"disco", false}});
        if (effectName == "Disco")
            return withDefaults(settings, {{"red", 125}, {"green", 125}, {"blue", 125}, {"disco", true}});
        return settings;
    }

    std::unordered_map<SDL_Keycode, size_t> _keyEffectMap;
};
}  // namespace camshit::parser
