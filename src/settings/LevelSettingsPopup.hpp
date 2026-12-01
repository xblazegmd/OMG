#pragma once

#include "LevelSettings.hpp"

#include <Geode/ui/Popup.hpp>
#include <Geode/ui/Button.hpp>
#include <Geode/ui/Label.hpp>
#include <Geode/ui/Toggler.hpp>
#include <Geode/ui/SliderNode.hpp>
#include <Geode/ui/TextInput.hpp>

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
    float m_startPercent;
    std::string m_reaction;

    geode::Button* m_resetBtn;
    geode::Label* m_disabledLabel;

    geode::Toggler* m_enabledToggler;
    geode::Label* m_enabledLabel;

    geode::Label* m_startPercentLabel;
    geode::SliderNode* m_startPercentSlider;
    geode::TextInput* m_startPercentTextInput;

    geode::Label* m_selectorTitle;
    geode::Label* m_selectorLabel;
    std::vector<geode::Button*> m_selectorButtons;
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
    void updateState();

    void onClose(CCObject* sender) override;
    void onArrow(int by);
};
