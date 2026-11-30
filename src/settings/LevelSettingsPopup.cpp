#include "LevelSettingsPopup.hpp"
#include "LevelSettings.hpp"

#include <Geode/ui/Label.hpp>
#include <Geode/ui/Button.hpp>
#include <Geode/ui/Toggler.hpp>
#include <Geode/ui/SliderNode.hpp>
#include <Geode/ui/Popup.hpp>

#include <Geode/ui/Layout.hpp>
#include <Geode/ui/GeodeUI.hpp>

using namespace geode::prelude;

CCNode* createTogglerWithNode(
    CCNode* node,
    bool toggled,
    Toggler::ToggleCallback callback
) {
    auto ret = CCNode::create();
    ret->setContentWidth(300);
    ret->setAnchorPoint({ .5f, .5f });
    ret->setLayout(
        RowLayout::create()
            ->setGap(10.f)
            ->setAutoScale(false)
    );

    auto toggler = Toggler::createWithStandardSprites(std::move(callback));
    toggler->setToggled(toggled);
    toggler->setScale(.7f);
    ret->addChild(toggler);

    ret->addChild(node);

    ret->updateLayout();
    return ret;
}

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
    if (!Popup::init(300.f, 255.f)) return false;
    m_levelID = std::move(levelID);
    m_settings = std::move(settings);

    m_enabled = m_settings->enabled;
    m_useLevelReactions = m_settings->useLevelReactions;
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
    settingsBtn->setScale(.9f);

    m_buttonMenu->addChildAtPosition(settingsBtn, Anchor::BottomRight, { -10, 10 });

    // Info button
    auto infoBtn = Button::createWithSpriteFrameName(
        "GJ_infoIcon_001.png",
        [](Button*) {
            geode::createQuickPopup(
                "OMG! Settings",
                "<cg>Enabled</c>: Enable reactions for this level\n"
                "<cy>Reaction</c>: Select a specific reaction for this level, or the default reaction\n"
                "<co>Use Level Reactions</c>: Uses only the reactions for this level\n"
                "<cl>Start %</c>: Change the percentage in which the reaction starts",
                "OK"
            );
        }
    );
    infoBtn->setScale(.8f);
    m_buttonMenu->addChildAtPosition(infoBtn, Anchor::TopRight, { -16, -16 });

    // Container
    auto container = CCLayer::create();
    container->setID("container"_spr);
    container->setLayout(
        ColumnLayout::create()
            ->setAxisReverse(true)
            ->setGap(13.f)
            ->setAutoScale(false)
    );

    // Enabled toggler
    auto enabledLabel = Label::create("Enabled", "bigFont.fnt");
    enabledLabel->setScale(.55f);

    auto enabledToggler = createTogglerWithNode(
        enabledLabel, m_enabled,
        [this](Toggler*, bool enabled) {
            m_enabled = enabled;
        }
    );
    enabledToggler->setID("enabled-toggler"_spr);
    container->addChild(enabledToggler);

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

    auto reactionLabel = Label::create("Reaction:", "bigFont.fnt");
    reactionLabel->setScale(.55f);
    reactionContaner->addChild(reactionLabel);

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
        return btn;
    };

    // Buttons
    auto leftBtn = createArrowBtn(-1);
    static_cast<CCSprite*>(leftBtn->getDisplayNode())->setFlipX(true);
    selector->addChildAtPosition(leftBtn, Anchor::Left, { 5.f, 0.f });

    auto rightBtn = createArrowBtn(1);
    selector->addChildAtPosition(rightBtn, Anchor::Right, { -5.f, 0.f });

    // Selection Label
    m_selectorLabel = Label::create("bigFont.fnt");
    m_selectorLabel->setLimitLabelWidth(100.f, .6f);
    selector->addChildAtPosition(m_selectorLabel, Anchor::Center);
    this->updateSelector();

    reactionContaner->addChild(selector);

    reactionContaner->updateLayout();
    container->addChild(reactionContaner);

    // Use Level Reaction Toggler
    auto labelContainer = CCNode::create();
    labelContainer->setContentSize({ 165.f, 20.f });
    labelContainer->setAnchorPoint({ .5f, .5f });

    auto levelReactionLabel = Label::create("Use Level Reaction", "bigFont.fnt");
    levelReactionLabel->setScale(.5f);
    labelContainer->addChildAtPosition(levelReactionLabel, Anchor::Center);

    auto levelReactionInfoBtn = Button::createWithSpriteFrameName(
        "GJ_infoIcon_001.png",
        [](Button*) {
            geode::createQuickPopup(
                "Use Level Reaction",
                "Use only the reactions for <co>this specific level</c> (e.g. use only the <cr>GRIEF</c> reactions when playing GRIEF).\n\n"
                "<cb>Suggestion by hahalol2000</c>",
                "OK"
            );
        }
    );
    levelReactionInfoBtn->setScale(.5f);
    labelContainer->addChildAtPosition(levelReactionInfoBtn, Anchor::Right, { 9.f, 5.f });

    auto levelReactionToggler = createTogglerWithNode(
        labelContainer, m_useLevelReactions,
        [this](Toggler*, bool enabled) {
            m_useLevelReactions = enabled;
            if (enabled) {
                geode::createQuickPopup(
                    "Not Implemented",
                    "<cy>Use Level Reaction</c> is not yet implemented. Please be patient!",
                    "OK"
                );
            }
        }
    );
    levelReactionToggler->setID("level-reaction-toggler"_spr);
    container->addChild(levelReactionToggler);

    // Start % slider
    auto startContainer = CCNode::create();
    startContainer->setID("start-percent-container"_spr);
    startContainer->setContentHeight(50);
    startContainer->setAnchorPoint({ .5f, .5f });
    startContainer->setLayout(
        ColumnLayout::create()
            ->setAxisReverse(true)
            ->setAutoScale(false)
    );

    // Label
    auto startLabel = Label::create("Start %", "bigFont.fnt");
    startLabel->setScale(.6f);
    startContainer->addChild(startLabel);

    // Slider
    auto startSlider = SliderNode::create([this](SliderNode*, float val) {
        m_startPercent = val;
    });
    startSlider->setMin(50.f);
    startSlider->setContentWidth(160.f);
    startSlider->setSnapStep(.05);
    startSlider->setValue(m_startPercent);
    startContainer->addChild(startSlider);

    // Slider Label (label with the slider %)
    auto startSliderLabel = Label::create("bigFont.fnt");
    startSliderLabel->setScale(.4f);
    startSliderLabel->setOpacity(229);

    startSlider->linkLabel(startSliderLabel, 2);
    startContainer->addChild(startSliderLabel);

    startContainer->updateLayout();
    container->addChild(startContainer);

    container->updateLayout();
    m_mainLayer->addChildAtPosition(container, Anchor::Center, { 0.f, -10.f });

    return true;
}

void LevelSettingsPopup::onClose(CCObject* sender) {
    Popup::onClose(sender);
    auto settings = LevelSettings {
        .enabled = m_enabled,
        .useLevelReactions = m_useLevelReactions,
        .startPercent = m_startPercent,
        .reaction = m_reaction
    };

    if (settings != *m_settings) {
        *m_settings = std::move(settings);
        saveLevelSettings(m_levelID, *m_settings);
    }
}

void LevelSettingsPopup::onArrow(int by) {
    auto size = m_selectorOptions.size();
    if (by > 0) {
        m_reaction = m_reaction >= size - 1 ?
            0 : m_reaction + 1;
    } else {
        m_reaction = m_reaction <= 0 ?
            size - 1 : m_reaction - 1;
    }
    this->updateSelector();
}

void LevelSettingsPopup::updateSelector() {
    m_selectorLabel->setText(m_selectorOptions.at(m_reaction));
}
