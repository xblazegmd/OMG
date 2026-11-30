#pragma once

#include "LevelSettings.hpp"

#include <Geode/ui/Popup.hpp>
#include <Geode/ui/Label.hpp>

#include <memory>
#include <string>
#include <vector>

class LevelSettingsPopup : public geode::Popup {
public:
    static LevelSettingsPopup* create(std::string levelID, std::shared_ptr<LevelSettings> settings);
protected:
    std::string m_levelID;
    std::shared_ptr<LevelSettings> m_settings;

    bool m_enabled;
    bool m_useLevelReactions;
    float m_startPercent;
    std::string m_reaction;

    geode::Label* m_selectorLabel;
    int m_selectorCurrent = 0;

    // Later I'll figure out a better way to store these
    std::vector<std::string> m_selectorOptions = {
        "Default",
        "Random",
        "Random (With Custom)",
		"Kenos (Npesta)",
		"Bloodbath (Riot)",		
		"Bloodlust (Knobbelboy)",
		"Nhelv (Kingsammelot)",				
		"Thinking Space II (Zoink)",
		"Slaugherhouse (SpaceUK's \"completion\")",
        "Flamewall (Cuatrocientos)",
		"Silent Clubstep (Doggie)",
		"Unnerfed Sary Never Clear (Glow)",
		"Rupture (Cold)",
		"Unnerfed Zodiac (nebnoob)",
		"Orbit (Zoink)",
		"Artificial Ascent (Kingsammelot)",
		"Deimos (Npesta)",
		"Tartarus (AeonAir)",
		"WOW (Npesta)",
		"Killbot (Kingsammelot)",
		"Tidal Wave (Zoink)",
		"Acheron (Zoink)",
		"Unnerfed Sakupen Circles (totalgd)",
		"Time Extreme (Vortrox)",
		"Yatagarasu (Vortrox)",
		"Boobawamba (Zoink)",
		"Thinking Space II (Wpopoff)",
		"Zodiac (Zoink)",
		"Slaugherhouse (RaeveZ)",
        "Grief (Doggie)",
        "Grief (Wpopoff)",
        "Grief (Zoink)",
        "Artemis 13 (Zoink)",
        "Society (Wpopoff)",
        "Azure Flare (Diamond)",
        "Firework (Trick)",
        "Apocalyptic Trilogy (Polterghast)",
        "Cycles X (Vortrox)",
        "Erebus (Vortrox)",
        "Omicron (Kingsammelot)",
        "Custom"
    };

    bool init(std::string levelID, std::shared_ptr<LevelSettings> settings);
    void onClose(CCObject* sender) override;

    void onArrow(int by);
};
