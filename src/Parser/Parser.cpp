/*
** EPITECH PROJECT, 2025
** Wtf-is-a-working-cam
** File description:
** Parser
*/

#include "Parser.hpp"

#include <fstream>
#include <iostream>
#include <stdexcept>

namespace camshit::parser {
Parser::Parser(const std::string& configFilePath) : _configFilePath(configFilePath) {}

void Parser::parse() {
    std::ifstream configFile(_configFilePath);
    if (!configFile) {
        throw std::runtime_error("Failed to open config file: " + _configFilePath);
    }

    nlohmann::json config;
    try {
        configFile >> config;
    } catch (const nlohmann::json::exception& error) {
        throw std::runtime_error("Failed to parse JSON config file '" + _configFilePath + "': " + error.what());
    }
    if (!config.is_array()) {
        throw std::runtime_error("Config file must contain an array of key bindings: " + _configFilePath);
    }

    _effects.clear();
    _keyEffectMap.clear();
    for (const auto& binding : config) {
        if (!binding.is_object() || !binding.contains("key") || !binding["key"].is_string()) {
            throw std::runtime_error("Each key binding must be an object with a string 'key'.");
        }
        const std::string key = binding["key"].get<std::string>();
        const auto keyIt = eventMap.find(key);
        if (keyIt == eventMap.end()) {
            throw std::runtime_error("Invalid key in config file: " + key);
        }
        if (!binding.contains("effects") || !binding["effects"].is_array()) {
            throw std::runtime_error("The 'effects' value for key '" + key + "' must be an array.");
        }

        for (const auto& effect : binding["effects"]) {
            if (!effect.is_object() || !effect.contains("name") || !effect["name"].is_string()) {
                throw std::runtime_error("Each effect for key '" + key + "' must have a string 'name'.");
            }
            const std::string name = effect["name"].get<std::string>();
            const auto effectIt = effectMap.find(name);
            if (effectIt == effectMap.end()) {
                throw std::runtime_error("Invalid effect in config file: " + name);
            }
            const nlohmann::json settings = effect.value("settings", nlohmann::json::object());
            if (!settings.is_object()) {
                throw std::runtime_error("The 'settings' value for effect '" + name + "' must be an object.");
            }
            addEffect(
                [this, name](const nlohmann::json& effectSettings) {
                    return createConfiguredEffect(name, effectSettings);
                },
                keyIt->second,
                settings);
        }
    }
}

std::shared_ptr<camshit::effects::IEffect> Parser::createConfiguredEffect(
    const std::string& name, const nlohmann::json& settings) const {
    auto effect = createEffectByName(name, settings);
    if (!settings.contains("runElse")) {
        return effect;
    }

    auto* effectWithFallback =
        dynamic_cast<camshit::effects::AEffect*>(effect.get());
    if (!effectWithFallback) {
        throw std::runtime_error(
            "The effect '" + name + "' does not support a 'runElse' effect.");
    }

    effectWithFallback->loadRunElse(
        [this](const std::string& fallbackName,
               const nlohmann::json& fallbackSettings) {
            return createEffectByName(fallbackName, fallbackSettings);
        });
    return effect;
}

std::shared_ptr<camshit::effects::IEffect> Parser::createEffectByName(
    const std::string& name, const nlohmann::json& settings) const {
    const auto effectIt = effectMap.find(name);
    if (effectIt == effectMap.end()) {
        throw std::runtime_error("Invalid effect in config file: " + name);
    }
    return effectIt->second(settings);
}

void Parser::addEffect(const std::function<std::shared_ptr<camshit::effects::IEffect>(const nlohmann::json&)>& createEffect, SDL_Keycode keyCode, const nlohmann::json& settings) {
    auto keyEffectIt = _keyEffectMap.find(keyCode);
    if (keyEffectIt == _keyEffectMap.end()) {
        _effects.emplace_back();
        _effects.back().push_back(createEffect(settings));
        _keyEffectMap[keyCode] = _effects.size() - 1;
    } else {
        _effects[keyEffectIt->second].push_back(createEffect(settings));
    }
}
}  // namespace camshit::parser
