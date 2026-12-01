#include <Geode/Geode.hpp>
#include <Geode/Enums.hpp>
#include <Geode/ui/Button.hpp>
#include <Geode/ui/BasedButtonSprite.hpp>

#include <Geode/utils/file.hpp>
#include <Geode/utils/random.hpp>
#include <Geode/utils/string.hpp>
#include <Geode/utils/StringMap.hpp>

#include <settings/LevelSettings.hpp>
#include <settings/LevelSettingsPopup.hpp>

#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>

#include <asp/fs.hpp>
#include <memory>
#include <string>

using namespace geode::prelude;

// GD editor levels have an "Auto Backup ID" the game uses for autosaves
// We can use that ID to differenciate between editor levels
inline std::string editorID(const std::string& autosaveID) {
    return fmt::format("editor-{}", autosaveID);
}

class $modify(PLHook, PlayLayer) {
    struct Fields {
        std::shared_ptr<LevelSettings> m_settings;
        utils::StringMap<std::string> m_files;
        std::vector<const std::string*> m_filesVector; // For easier/faster lookups by index
        bool m_playingSound = false;
    };

    bool init (GJGameLevel* level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects)) return false;
        m_fields->m_settings = std::make_shared<LevelSettings>(
            LevelSettings::loadFromID(
                m_level->m_levelType == GJLevelType::Editor ?
                    editorID(m_level->m_autoBackupID) :
                    utils::numToString<int>(m_level->m_levelID)
            )
        );

        m_fields->m_files = {
			{"Kenos (Npesta)", 								"npesta-kenos.ogg"},
			{"Bloodbath (Riot)", 							"riot-bloodbath.ogg"},
			{"Bloodlust (Knobbelboy)", 						"knobbelboy-bloodlust.ogg"},
			{"Nhelv (Kingsammelot)", 						"kingsammelot-nhelv.ogg"},
			{"Thinking Space II (Zoink)", 					"zoink-ts2.ogg"},
			{"Slaugherhouse (SpaceUK's \"completion\")", 	getNormalOrSwear("spaceuk", "swearuk", "slaughterhouse")},
            {"Flamewall (Cuatrocientos)",                   "cuatrocientos-flamewall.ogg"},
			{"Silent Clubstep (Doggie)", 					"doggie-silentclubstep.ogg"},
			{"Unnerfed Sary Never Clear (Glow)", 			"glow-unsaryneverclear.ogg"},
			{"Rupture (Cold)", 								"cold-rupture.ogg"},
			{"Unnerfed Zodiac (nebnoob)", 					"nebnoob-unzodiac.ogg"},
			{"Orbit (Zoink)", 								getNormalOrSwear("zoink", "swoink", "orbit")},
			{"Artificial Ascent (Kingsammelot)", 			"kingsammelot-artificialascent.ogg"},
			{"Deimos (Npesta)", 							getNormalOrSwear("npesta", "swearpesta", "deimos")},
			{"Tartarus (AeonAir)", 							"aeonair-tartarus.ogg"},
			{"WOW (Npesta)", 								"npesta-wow.ogg"},
			{"Killbot (Kingsammelot)", 						"kingsammelot-killbot.ogg"},
			{"Tidal Wave (Zoink)", 							getNormalOrSwear("zoink", "swoink", "tw")},
			{"Acheron (Zoink)",								getNormalOrSwear("zoink", "swoink", "acheron")},
			{"Unnerfed Sakupen Circles (totalgd)", 			"totalgd-uskc.ogg"},
			{"Time Extreme (Vortrox)", 						"vortrox-timeextreme.ogg"},
			{"Yatagarasu (Vortrox)", 						"vortrox-yata.ogg"},
			{"Boobawamba (Zoink)", 							getNormalOrSwear("zoink", "swoink", "boobawamba")},
			{"Thinking Space II (Wpopoff)",					"wpopoff-ts2.ogg"},
			{"Zodiac (Zoink)",								"zoink-zodiac.ogg"},
			{"Slaugherhouse (RaeveZ)", 						"raevez-slaughterhouse.ogg"},
            {"Grief (Doggie)",                              "doggie-grief.ogg"},
            {"Grief (Wpopoff)",                             getNormalOrSwear("wpopoff", "wswearoff", "grief")},
            {"Grief (Zoink)",                               getNormalOrSwear("zoink", "swoink", "grief")},
            {"Artemis 13 (Zoink)",                          getNormalOrSwear("zoink", "swoink", "artemis13")},
            {"Society (Wpopoff)",                           "wpopoff-society.ogg"},
            {"Azure Flare (Diamond)",                       "diamond-azure.ogg"},
            {"Firework (Trick)",                            "trick-firework.ogg"},
            {"Apocalyptic Trilogy (Polterghast)",           "polterghast-apt.ogg"},
            {"Cycles X (Vortrox)",                          "vortrox-cyclesx.ogg"},
            {"Erebus (Vortrox)",                            "vortrox-erebus.ogg"},
            {"Omicron (Kingsammelot)",                      "kingsammelot-omicron.ogg"}
		};
        m_fields->m_filesVector.reserve(m_fields->m_files.size());
        for (const auto& [_, reaction] : m_fields->m_files) {
            m_fields->m_filesVector.push_back(&reaction);
        }

        return true;
    }

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);
        if (m_fields->m_playingSound) return;
        if (this->getCurrentPercent() > m_fields->m_settings->startPercent) {
            playSound();
        }
    }

	void playEndAnimationToPos(CCPoint position) {
		PlayLayer::playEndAnimationToPos(position);
        if (m_fields->m_playingSound) return;
		playSound();
	}

	void playPlatformerEndAnimationToPos(CCPoint position, bool instant) {
		PlayLayer::playPlatformerEndAnimationToPos(position, instant);
        if (m_fields->m_playingSound) return;
		playSound();
	}

    void resetLevel() {
        PlayLayer::resetLevel();
        m_fields->m_playingSound = false;
    }

	void playSound() {
		auto mod = Mod::get();
		if (!mod->getSettingValue<bool>("quick-enable")) return;
        if (!m_fields->m_settings->enabled) return;

		if (mod->getSettingValue<bool>("no-practice") && m_isPracticeMode) return;
		if (mod->getSettingValue<bool>("no-startpos") && m_isTestMode) return;
		if (mod->getSettingValue<bool>("no-normal") && !m_isPracticeMode && !m_isTestMode) return;
		if (mod->getSettingValue<bool>("no-platformer") && m_isPlatformer) return;

        m_fields->m_playingSound = true;

		auto reaction = this->getReactionPath();
		if (reaction.isErr()) {
			log::error("{}", reaction.unwrapErr());
			return;
		}

		auto audioEngine = FMODAudioEngine::get();
		audioEngine->m_globalChannel->setPaused(false);
		audioEngine->playEffectAdvanced(
			std::move(reaction).unwrap().string(),
			1.f,
			0, // idk what this is (I don't think anyone knows)
			mod->getSettingValue<int64_t>("volume") / 100.f, // volume
			1.f, false, false, 0, 0, 0, 0, false, 0, false, // stuff we don't care abt
			true, // this should remove lag (I think)
			0, 0, 0, 0 // we also don't care abt this
		);
	}

	Result<asp::fs::Path> getReactionPath() {
		auto resources = Mod::get()->getResourcesDir();

		std::string reaction = m_fields->m_settings->reaction;
        if (reaction == "Default") {
		    reaction = Mod::get()->getSettingValue<std::string>("reaction");
        }

		if (reaction == "Random") {
			// BUT IS IT POSSIBLE WITH ACCURATE HITBOXES???????
			if (random::chance(0.001))
				return Ok(resources / "accurate-hitboxes.ogg");

            int idx = random::generate(0, m_fields->m_filesVector.size());
            return Ok(resources / *m_fields->m_filesVector[idx]);
		} else if (reaction == "Random (With Custom)") {
			if (random::chance(0.001))
				return Ok(resources / "accurate-hitboxes.ogg");

            auto idx = random::generate(0, m_fields->m_filesVector.size() + 1);
            if (idx == m_fields->m_filesVector.size()) {
                return getCustomReaction();
            }

            return Ok(resources / *m_fields->m_filesVector[idx]);
		} else if (reaction == "Custom") {
			return getCustomReaction();
		} else if (auto it = m_fields->m_files.find(reaction); it != m_fields->m_files.end()) {
			return Ok(resources / it->second);
		}

		// This should be unreachable so if we reach this, it's definitely a bug
		log::error("Please report this issue to the OMG! developer");
		return Err("Unknown reaction: {} (THIS SHOULD BE UNREACHABLE)", reaction);
	}

	inline std::string getNormalOrSwear(
		const std::string& normal,
		const std::string& swear,
		const std::string& level
	) {
		return fmt::format("{}-{}.ogg", Mod::get()->getSettingValue<bool>("swearuk") ? swear : normal, level);
	}

	Result<asp::fs::Path> getCustomReaction() const {
		auto reaction = Mod::get()->getSettingValue<asp::fs::Path>("custom-reaction");
        if (!reaction.exists()) {
			return Err("The custom reaction's file was not found");
        }
		return Ok(reaction);
	}
};

class $modify(PSLHook, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();
        if (!Mod::get()->getSettingValue<bool>("level-settings-button")) return;

        auto leftMenu = m_mainLayer->getChildByID("right-button-menu");
        if (!leftMenu) return;

        auto spr = CircleButtonSprite::createWithSprite(
            "icon1.png"_spr, .9f,
            Mod::get()->getSettingValue<bool>("quick-enable") ?
                CircleBaseColor::Green : CircleBaseColor::Gray
        );
        spr->setScale(.56f);

        auto btn = Button::createWithNode(spr, [](Button*) {
            auto pl = PlayLayer::get();
            if (!pl) {
                Notification::create(
                    "Failed to open settings (could not access PlayLayer)\n"
                    "Report this bug to the OMG! developer",
                    NotificationIcon::Error
                )->show();
                return;
            }

            auto lvl = pl->m_level;
            LevelSettingsPopup::create(
                lvl->m_levelType == GJLevelType::Editor ?
                    editorID(lvl->m_autoBackupID) :
                    utils::numToString<int>(lvl->m_levelID),
                static_cast<PLHook*>(pl)->m_fields->m_settings
            )->show();
        });
        leftMenu->addChild(btn);
        leftMenu->updateLayout();
    }
};
