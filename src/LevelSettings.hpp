#pragma once

#include <Geode/Result.hpp>
#include <matjson.hpp>

#include <memory>
#include <string>
#include <unordered_map>

struct LevelSettings {
    bool enabled;
    bool useLevelReactions;
    float startPercent;
    std::string reaction;

    static inline LevelSettings defaultSettings() {
        return LevelSettings {
            .enabled = true,
            .useLevelReactions = false,
            .startPercent = 100.f,
            .reaction = "Default",
        };
    }

    static LevelSettings loadFromID(int levelID);
    static std::shared_ptr<LevelSettings> loadFromLevel(int levelID);

    bool operator==(const LevelSettings& other) const = default;
    bool operator!=(const LevelSettings& other) const {
        return !(*this == other);
    }
};

template <>
struct matjson::Serialize<LevelSettings> {
    static geode::Result<LevelSettings> fromJson(const matjson::Value& value) {
        GEODE_UNWRAP_INTO(bool enabled, value["enabled"].asBool());
        GEODE_UNWRAP_INTO(bool useLevelReactions, value["useLevelReactions"].asBool());
        GEODE_UNWRAP_INTO(float startPercent, value["startPercent"].asFloat());
        GEODE_UNWRAP_INTO(std::string reaction, value["reaction"].asString());

        return geode::Ok(LevelSettings {
            enabled,
            useLevelReactions,
            startPercent,
            reaction
        });
    }

    static matjson::Value toJson(const LevelSettings& value) {
        return matjson::makeObject({
            { "enabled", value.enabled },
            { "useLevelReactions", value.useLevelReactions },
            { "startPercent", value.startPercent },
            { "reaction", value.reaction }
        });
    }
};

using LevelSettingsMap = std::unordered_map<std::string, LevelSettings>;

inline LevelSettingsMap getLevelSettings() {
    return geode::Mod::get()->getSavedValue<LevelSettingsMap>("settings");
}

void saveLevelSettings(int levelID, const LevelSettings& newSettings);
