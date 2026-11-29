#pragma once

#include <Geode/ui/Popup.hpp>
#include <Geode/ui/Label.hpp>

class LevelSettingsPopup : public geode::Popup {
public:
    static LevelSettingsPopup* create();
protected:
    geode::Label* m_selectorLabel;
    geode::Label* m_startPercentSliderLabel;

    bool init();
};
