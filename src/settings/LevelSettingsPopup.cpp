#include "LevelSettingsPopup.hpp"
#include "LevelSettings.hpp"

#include <Geode/ui/Label.hpp>
#include <Geode/ui/Button.hpp>
#include <Geode/ui/Toggler.hpp>
#include <Geode/ui/TextInput.hpp>
#include <Geode/ui/SliderNode.hpp>
#include <Geode/ui/Popup.hpp>

#include <Geode/ui/Layout.hpp>
#include <Geode/ui/GeodeUI.hpp>

#include <Geode/utils/ranges.hpp>

using namespace geode::prelude;

LevelSettingsPopup* LevelSettingsPopup::create(std::string levelID, std::shared_ptr<LevelSettings> settings) {
    auto ret = new LevelSettingsPopup();
    if (ret->init(std::move(levelID), std::move(settings))) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool LevelSettingsPopup::init(std::string levelID, std::shared_ptr<LevelSettings> settings) {
    if (!Popup::init(270.f, 240.f)) return false;
    m_levelID = std::move(levelID);
    m_settings = std::move(settings);

    m_enabled = m_settings->enabled;
    m_startPercent = m_settings->startPercent;
    m_reaction = m_settings->reaction;

    this->setTitle("OMG! Settings", "bigFont.fnt", .5f);

    // Offset close button
    m_closeBtn->setScale(1.1f);
    m_closeBtn->setLayoutOptions(
        m_closeBtn->getLayoutOptions<AnchorLayoutOptions>()
            ->setOffset({ 10, -10 })
    );

    // Settings button
    auto settingsBtn = Button::createWithSpriteFrameName(
        "GJ_optionsBtn02_001.png",
        [](Button*) {
            geode::openSettingsPopup(Mod::get());
        }
    );
    settingsBtn->setID("settings-btn"_spr);
    settingsBtn->setScale(1.1f);
    m_buttonMenu->addChildAtPosition(settingsBtn, Anchor::BottomRight, { -10, 10 });

    // Reset button
    m_resetBtn = Button::createWithSpriteFrameName(
        "GJ_updateBtn_001.png",
        [this](Button*) {
            geode::createQuickPopup(
                "Reset Settings",
                "Are you sure you want to <cr>reset</c> ALL settings for this level?",
                "No", "Yes",
                [this](FLAlertLayer*, bool btn2) {
                    if (btn2) {
                        *m_settings = LevelSettings::defaultSettings();

                        m_enabled = m_settings->enabled;
                        m_startPercent = m_settings->startPercent;
                        m_reaction = m_settings->reaction;

                        m_enabledToggler->setToggled(m_enabled);
                        m_selectorLabel->setText(m_reaction);
                        m_startPercentSlider->setValue(m_startPercent);

                        resetLevelSettings(m_levelID);
                    }
                }
            );
        }
    );
    m_resetBtn->setID("reset-btn"_spr);
    m_buttonMenu->addChildAtPosition(m_resetBtn, Anchor::BottomLeft, { 10, 10 });

    // Info button
    auto infoBtn = Button::createWithSpriteFrameName(
        "GJ_infoIcon_001.png",
        [](Button*) {
            geode::createQuickPopup(
                "OMG! Settings",
                "<cg>Enabled</c>: Enable reactions for this level\n"
                "<cy>Reaction</c>: Select a specific reaction for this level, or the default reaction\n"
                "<cl>Start %</c>: Change the percentage in which the reaction starts",
                "OK"
            );
        }
    );
    infoBtn->setScale(.8f);
    m_buttonMenu->addChildAtPosition(infoBtn, Anchor::TopRight, { -16, -16 });

    // "Mod is disabled!" label
    m_disabledLabel = Label::create("Mod is disabled!", "bigFont.fnt");
    m_disabledLabel->setScale(.4f);
    m_disabledLabel->setColor({ 235, 35, 112 });
    m_mainLayer->addChildAtPosition(m_disabledLabel, Anchor::Bottom, { 0, 15 });

    // Container
    auto container = CCLayer::create();
    container->setID("container"_spr);
    container->setLayout(
        ColumnLayout::create()
            ->setAxisReverse(true)
            ->setGap(15.f)
            ->setAutoScale(false)
    );

    // Enabled toggler
    auto enabledContainer = CCNode::create();
    enabledContainer->setID("enabled-toggler"_spr);
    enabledContainer->setContentWidth(300);
    enabledContainer->setAnchorPoint({ .5f, .5f });
    enabledContainer->setLayout(
        RowLayout::create()
            ->setGap(10.f)
            ->setAutoScale(false)
    );

    m_enabledToggler = Toggler::createWithStandardSprites(
        [this](Toggler*, bool enabled) {
            m_enabled = enabled;
        }
    );
    m_enabledToggler->setScale(.7f);
    m_enabledToggler->setToggled(m_enabled);
    enabledContainer->addChild(m_enabledToggler);

    m_enabledLabel = Label::create("Enabled", "bigFont.fnt");
    m_enabledLabel->setScale(.55f);
    enabledContainer->addChild(m_enabledLabel);

    enabledContainer->updateLayout();
    container->addChild(enabledContainer);

    // Reaction
    auto reactionContaner = CCNode::create();
    reactionContaner->setID("reaction"_spr);
    reactionContaner->setContentHeight(55.f);
    reactionContaner->setAnchorPoint({ .5f, .5f });
    reactionContaner->setLayout(
        ColumnLayout::create()
            ->setAxisReverse(true)
            ->setAutoScale(false)
    );

    m_selectorTitle = Label::create("Reaction:", "bigFont.fnt");
    m_selectorTitle->setScale(.55f);
    reactionContaner->addChild(m_selectorTitle);

    // Selector
    auto selector = CCLayer::create();
    selector->setID("selector"_spr);
    selector->setContentSize({ 140.f, 30.f });
    selector->setAnchorPoint({ .5f, .5f });

    auto createArrowBtn = [this](int by) {
        auto btn = Button::createWithSpriteFrameName(
            "navArrowBtn_001.png",
            [this, by](Button*) {
                this->onArrow(by);
            }
        );
        btn->setScale(.5f);
        m_selectorButtons.push_back(btn);
        return btn;
    };

    // Buttons
    auto leftBtn = createArrowBtn(-1);
    static_cast<CCSprite*>(leftBtn->getDisplayNode())->setFlipX(true);
    selector->addChildAtPosition(leftBtn, Anchor::Left, { 5.f, 0.f });

    auto rightBtn = createArrowBtn(1);
    selector->addChildAtPosition(rightBtn, Anchor::Right, { -5.f, 0.f });

    // Selection Label
    m_selectorLabel = Label::create(m_reaction, "bigFont.fnt");
    m_selectorLabel->setLimitLabelWidth(100.f, .6f);
    selector->addChildAtPosition(m_selectorLabel, Anchor::Center);

    reactionContaner->addChild(selector);

    reactionContaner->updateLayout();
    container->addChild(reactionContaner);

    // Start % slider
    auto startContainer = CCNode::create();
    startContainer->setID("start-percent-container"_spr);
    startContainer->setContentHeight(60);
    startContainer->setAnchorPoint({ .5f, .5f });
    startContainer->setLayout(
        ColumnLayout::create()
            ->setAxisReverse(true)
            ->setGap(10.f)
            ->setAutoScale(false)
    );

    // Label
    m_startPercentLabel = Label::create("Start %", "bigFont.fnt");
    m_startPercentLabel->setScale(.6f);
    startContainer->addChild(m_startPercentLabel);

    // Slider
    m_startPercentSlider = SliderNode::create([this](SliderNode*, float val) {
        m_startPercent = val;
    });
    m_startPercentSlider->getThumb()->setScale(.9f);
    m_startPercentSlider->setMin(50.f);
    m_startPercentSlider->setContentWidth(160.f);
    m_startPercentSlider->setSnapStep(.25f);
    m_startPercentSlider->setValue(m_startPercent);
    startContainer->addChild(m_startPercentSlider);

    // Slider Text Input
    m_startPercentTextInput = TextInput::create(75.f, "%");
    m_startPercentTextInput->setScale(.6f);
    m_startPercentTextInput->setCommonFilter(CommonFilter::UFloat);
    m_startPercentTextInput->setNumericMode(true);

    // You're welcome mobile users :)
    #ifdef GEODE_IS_MOBILE
    auto movePopup = [this](float by) {
        m_mainLayer->runAction(
            CCMoveBy::create(.3f, { 0, by * 135 })
        );
    };

    m_startPercentTextInput->addFocusCallback("onFocus", [movePopup] {
        movePopup(1);
    });

    m_startPercentTextInput->addUnfocusCallback("onUnfocus", [movePopup] {
        movePopup(-1);
    });
    #endif

    m_startPercentSlider->linkTextInput(m_startPercentTextInput, 2);
    startContainer->addChild(m_startPercentTextInput);

    startContainer->updateLayout();
    container->addChild(startContainer);

    container->updateLayout();
    m_mainLayer->addChildAtPosition(container, Anchor::Center, { 0.f, -10.f });

    this->addEventListener(SettingChangedEventV3(Mod::get(), "quick-enable"), [this](auto) {
        this->updateState();
    });

    this->updateState();
    return true;
}

// Attempt to follow DRY
#define SET_COLOR_ENABLED(var, cond) \
    var->setColor(cond ? ccWHITE : ccc3(200, 200, 200)); \
    var->setOpacity(cond ? 255 : 155)

void LevelSettingsPopup::updateState() {
    bool enabled = Mod::get()->getSettingValue<bool>("quick-enable");

    m_disabledLabel->setVisible(!enabled);

    m_enabledToggler->setEnabled(enabled);
    SET_COLOR_ENABLED(m_enabledToggler, enabled);
    SET_COLOR_ENABLED(m_enabledLabel, enabled);

    SET_COLOR_ENABLED(m_selectorTitle, enabled);
    for (const auto& button : m_selectorButtons) {
        button->setEnabled(enabled);
        SET_COLOR_ENABLED(button, enabled);
    }
    SET_COLOR_ENABLED(m_selectorLabel, enabled);

    // Disable "Start %" slider on platformer mode
    bool startPercentEnabled = enabled;
    auto pl = PlayLayer::get();
    if (pl) startPercentEnabled = enabled && !pl->m_isPlatformer;

    SET_COLOR_ENABLED(m_startPercentLabel, startPercentEnabled);

    m_startPercentSlider->setEnabled(startPercentEnabled);
    SET_COLOR_ENABLED(m_startPercentSlider, startPercentEnabled);

    m_startPercentTextInput->setEnabled(startPercentEnabled);
    m_startPercentTextInput->setTextColor(startPercentEnabled ? to4B(ccWHITE, 255) : to4B(ccc3(200, 200, 200), 155));

    m_resetBtn->setEnabled(enabled);
}

void LevelSettingsPopup::onClose(CCObject* sender) {
    Popup::onClose(sender);
    auto settings = LevelSettings {
        .enabled = m_enabled,
        .startPercent = m_startPercent,
        .reaction = m_reaction
    };

    if (settings != *m_settings) {
        *m_settings = std::move(settings);

        if (*m_settings == LevelSettings::defaultSettings()) {
            resetLevelSettings(m_levelID);
        } else {
            saveLevelSettings(m_levelID, *m_settings);
        }
    }
}

void LevelSettingsPopup::onArrow(int by) {
    auto size = m_selectorOptions.size();
    int index = ranges::indexOf(m_selectorOptions, m_reaction).value_or(0);
    if (by > 0) {
        index = index < size - 1 ? index + 1 : 0;
    } else {
        index = index > 0 ? index - 1 : size - 1;
    }
    m_reaction = m_selectorOptions.at(index);
    m_selectorLabel->setText(m_reaction);
}
