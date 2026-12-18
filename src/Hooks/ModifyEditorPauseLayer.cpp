#include <Geode/Geode.hpp>
#include <Geode/binding/GameToolbox.hpp>
#include <Geode/modify/EditorPauseLayer.hpp>
#include <UI/HostPopup.hpp>

using namespace geode::prelude;

class $modify(ModifiedEditorPauseLayer, EditorPauseLayer) {

    struct Fields {
        HostPopup* m_lobbyPopup = nullptr;
    };

    bool init(LevelEditorLayer* p0) {

        if (!EditorPauseLayer::init(p0)) {
            return false;
        }


        // Thank you miss tinker man
        auto menu = this->getChildByID("settings-menu");
        if (!menu) return true;

        auto bg = NineSlice::create("geode.loader/GE_square03.png");
        bg->setContentSize({82.f, 26.f});
        bg->setLayout(SimpleRowLayout::create()
            ->setGap(4.f)
            ->setMainAxisScaling(AxisScaling::Scale)
            ->setCrossAxisScaling(AxisScaling::Scale)
            ->setPadding({8.f, 4.f, 8.f, 6.f})
        );


        auto label = Label::create("CT", "bigFont.fnt");
        label->setLimitLabelWidth(56.f, 0.5f, 0.01f);
        bg->addChild(label);

        auto icon = CCSprite::createWithSpriteFrameName("particle_196_001.png");
        bg->addChild(icon);
        bg->updateLayout();

        auto button = CCMenuItemExt::createSpriteExtra(bg, [this] (auto sender) {
            // auto netManager = NetManager::get();

            // if (!NetManager::getIsInLobby()) {
            //     // TODO: Shorten this
            //     m_fields->m_lobbyPopup = LobbyPopup::create(eLobbyHostPopup);
                
            // } 
            // else if (netManager->m_isHost) {
            //     m_fields->m_lobbyPopup = LobbyPopup::create(eLobbyHostingPopup);
            // } 
            // else {
            //     m_fields->m_lobbyPopup = LobbyPopup::create(eLobbyJoinedUserPopup);
            // }


            // // Make sure we really did in fact create a popup
            // if (m_fields->m_lobbyPopup) {
            //     m_fields->m_lobbyPopup->show();
            // }
            
            log::debug("onHostPopupButton() called");
            auto fields = this->m_fields.self();
            fields->m_lobbyPopup = HostPopup::create();
            if (fields->m_lobbyPopup) {
                fields->m_lobbyPopup->show();
            }

            if (!Mod::get()->setSavedValue("shown-beta-warning", true)) {
                FLAlertLayer::create(
                    "Warning:",
                    "Create together is currently in beta! <co>Issues can and will arrise</c>, so please make sure you <cp>back up your levels</c> beforehand!",
                    "Continue"
                )->show();
            }

            playClickSound();
        });
        
        button->setZOrder(2000);
        button->setID("host-button"_spr);

        menu->addChild(button);
        menu->updateLayout();

        // if (!Mod::get()->getSavedValue<bool>("shown-beta-warning")) {
        //     auto sickassParticles = CCParticleSystemQuad::create();
        //     GameToolbox::particleFromString(
        //         "110a10a3a0.25a33a90a26a0a10a15a15a0a0a0a0a99a0a40a1a0a0a0.211765a0a0.733333a0a1a0a1a0a0a1a0a0a0.341176a0.17a0.972549a0.73a0.858824a0.69a1a0.63a0a0a0a0a0a0a0a0a0a0a0a2a1a0a0a0a159a0a0a0a0a0a0a0a0a0a0a0a0a0a0",
        //         sickassParticles,
        //         false
        //     );
        //     sickassParticles->setZOrder(-5);
        //     hostPopupButton->addChildAtPosition(sickassParticles, Anchor::Center);
        // }
        return true;
    }

    // TODO: There might be an issue with exiting the lobby before you get to confirm exiting on the popup.
    void onSaveAndPlay(CCObject* sender) {
        log::debug("onSaveAndPlay() called");
        if (NetManager::get()->m_isHosting) {
            FLAlertLayer::create(
                "In Progress",
                "Playtesting is currently being worked at. It will be added in a future update.",
                "Ok"
            )->show();
        } else {
            ModifiedEditorPauseLayer::onSaveAndPlay(sender);
        }
    }
};