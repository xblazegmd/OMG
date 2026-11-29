#include "LevelSettingsPopup.hpp"

#include <Geode/ui/Label.hpp>
#include <Geode/ui/Button.hpp>
#include <Geode/ui/Toggler.hpp>
#include <Geode/ui/SliderNode.hpp>
#include <Geode/ui/Popup.hpp>

#include <Geode/ui/Layout.hpp>
#include <Geode/ui/GeodeUI.hpp>

using namespace geode::prelude;

CCNode* createTogglerWithNode(CCNode* node, bool toggled, Toggler::ToggleCallback callback) {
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

LevelSettingsPopup* LevelSettingsPopup::create() {
    auto ret = new LevelSettingsPopup();
    if (ret->init()) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool LevelSettingsPopup::init() {
    if (!Popup::init(300.f, 255.f)) return false;
    this->setTitle("OMG! Reactions", "bigFont.fnt", .5f);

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
                "OMG! Reactions",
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
        enabledLabel, true,
        [](Toggler*, bool) {}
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

    auto createArrowBtn = [this](Button::ButtonCallback cb, int by) {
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
    auto leftBtn = createArrowBtn([](Button*) {}, -1);
    static_cast<CCSprite*>(leftBtn->getDisplayNode())->setFlipX(true);
    selector->addChildAtPosition(leftBtn, Anchor::Left, { 5.f, 0.f });

    auto rightBtn = createArrowBtn([](Button*) {}, 1);
    selector->addChildAtPosition(rightBtn, Anchor::Right, { -5.f, 0.f });

    // Selection Label
    m_selectorLabel = Label::create(m_reactionNames.at(0), "bigFont.fnt");
    m_selectorLabel->setLimitLabelWidth(100.f, .6f);
    selector->addChildAtPosition(m_selectorLabel, Anchor::Center);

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
        labelContainer, false,
        [](Toggler*, bool enabled) {
            if (enabled) {
                FLAlertLayer::create(
                    "Not Implemented",
                    "<cy>Use Level Reaction</c> is not yet implemented. Please be patient!",
                    "OK"
                )->show();
            }
        }
    );
    levelReactionToggler->setID("level-reaction-toggler"_spr);
    container->addChild(levelReactionToggler);

    // Start % slider
    auto startPercentContainer = CCNode::create();
    startPercentContainer->setID("start-percent-container"_spr);
    startPercentContainer->setContentHeight(50);
    startPercentContainer->setAnchorPoint({ .5f, .5f });
    startPercentContainer->setLayout(
        ColumnLayout::create()
            ->setAxisReverse(true)
            ->setAutoScale(false)
    );

    // Label
    auto startPercentLabel = Label::create("Start %", "bigFont.fnt");
    startPercentLabel->setScale(.6f);
    startPercentContainer->addChild(startPercentLabel);

    // Slider
    auto startPercentSlider = SliderNode::create([this](SliderNode*, float val) {});
    startPercentSlider->setMin(50.f);
    startPercentSlider->setContentWidth(160.f);
    startPercentSlider->setSnapStep(.05);
    startPercentContainer->addChild(startPercentSlider);

    // Slider Label (label with the slider %)
    auto startPercentSliderLabel = Label::create("bigFont.fnt");
    startPercentSliderLabel->setScale(.4f);
    startPercentSliderLabel->setOpacity(229);

    startPercentSlider->linkLabel(startPercentSliderLabel, 2);
    startPercentContainer->addChild(startPercentSliderLabel);

    startPercentContainer->updateLayout();
    container->addChild(startPercentContainer);

    container->updateLayout();
    m_mainLayer->addChildAtPosition(container, Anchor::Center, { 0.f, -10.f });

    return true;
}

void LevelSettingsPopup::onArrow(int by) {
    auto size = m_reactionNames.size();
    if (by > 0) {
        m_selectorCurrent = m_selectorCurrent >= size - 1 ?
            0 : m_selectorCurrent + 1;
    } else {
        m_selectorCurrent = m_selectorCurrent <= 0 ?
            size - 1 : m_selectorCurrent - 1;
    }
    m_selectorLabel->setText(m_reactionNames.at(m_selectorCurrent));
}
