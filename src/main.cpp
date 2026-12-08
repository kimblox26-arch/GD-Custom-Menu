
#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class $modify(MyMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        auto menu = this->getChildByID("bottom-menu");

        if (!menu) {
            log::error("Bottom menu not found");
            return true;
        }

        auto sprite = CCSprite::createWithSpriteFrameName(
            "GJ_likeBtn_001.png"
        );

        if (!sprite) {
            log::error("Button sprite not found");
            return true;
        }

        auto button = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(MyMenuLayer::onCustomMenu)
        );

        button->setID("gd-custom-menu-button"_spr);
        menu->addChild(button);
        menu->updateLayout();

        auto panel = CCLayerColor::create(
            ccc4(25, 35, 55, 235)
        );

        if (!panel) {
            log::error("Menu panel creation failed");
            return true;
        }

        panel->setID("custom-menu-panel"_spr);
        panel->setContentSize({260.f, 170.f});
        panel->setAnchorPoint({0.5f, 0.5f});

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        panel->setPosition(
            winSize.width / 2,
            winSize.height / 2
        );

        auto title = CCLabelBMFont::create(
            "J.A.R.V.I.S. MENU v1.0.1",
            "bigFont.fnt"
        );

        title->setPosition({130.f, 140.f});
        title->setScale(0.55f);
        panel->addChild(title);

        auto closeSprite = CCSprite::createWithSpriteFrameName(
            "GJ_closeBtn_001.png"
        );

        if (closeSprite) {
            auto closeButton = CCMenuItemSpriteExtra::create(
                closeSprite,
                this,
                menu_selector(MyMenuLayer::onCloseMenu)
            );

            auto closeMenu = CCMenu::create();
            closeMenu->setPosition({0.f, 0.f});
            closeButton->setPosition({235.f, 145.f});
            closeMenu->addChild(closeButton);
            panel->addChild(closeMenu);
        }

        auto info = CCLabelBMFont::create(
            "CUSTOM CONTROL PANEL",
            "bigFont.fnt"
        );

        info->setPosition({130.f, 85.f});
        info->setScale(0.38f);
        panel->addChild(info);

        panel->setVisible(false);
        this->addChild(panel, 100);

        return true;
    }

    void onCustomMenu(CCObject*) {
        auto panel = this->getChildByID(
            "custom-menu-panel"_spr
        );

        if (panel) {
            panel->setVisible(!panel->isVisible());
        }
    }

    void onCloseMenu(CCObject*) {
        auto panel = this->getChildByID(
            "custom-menu-panel"_spr
        );

        if (panel) {
            panel->setVisible(false);
        }
    }
};

