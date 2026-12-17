#include "LevelSettings.hpp"

#include <Geode/loader/Mod.hpp>
#include <Geode/utils/general.hpp>
#include <memory>

using namespace geode::prelude;

std::shared_ptr<LevelSettings> LevelSettings::loadFromID(const std::string& levelID) {
    auto settings = getLevelSettings();
    if (auto it = settings.find(levelID); it != settings.end()) {
        return std::make_shared<LevelSettings>(it->second);
    }
    return std::make_shared<LevelSettings>(defaultSettings());
}

void saveLevelSettings(const std::string& levelID, const LevelSettings& newSettings) {
    auto settings = getLevelSettings();
    settings[levelID] = newSettings;
    Mod::get()->setSavedValue("settings", settings);
}

void resetLevelSettings(const std::string& levelID) {
    auto settings = getLevelSettings();
    if (auto it = settings.find(levelID); it != settings.end()) {
        settings.erase(it);
        Mod::get()->setSavedValue("settings", settings);
    }
}
