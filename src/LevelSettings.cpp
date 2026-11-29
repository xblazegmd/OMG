#include <LevelSettings.hpp>

#include <Geode/loader/Mod.hpp>
#include <Geode/utils/general.hpp>

using namespace geode::prelude;

LevelSettings LevelSettings::loadFromID(int levelID) {
    auto settings = getLevelSettings();
    if (auto it = settings.find(utils::numToString(levelID)); it != settings.end()) {
        return it->second;
    }
    return defaultSettings();
}

void saveLevelSettings(int levelID, const LevelSettings& newSettings) {
    auto settings = getLevelSettings();
    settings[utils::numToString(levelID)] = newSettings;
    Mod::get()->setSavedValue("settings", settings);
}
