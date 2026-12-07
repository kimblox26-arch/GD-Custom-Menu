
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

        return true;
    }

    void onCustomMenu(CCObject*) {
        FLAlertLayer::create(
            "GD Custom Menu",
            "Custom menu is working!",
            "OK"
        )->show();
    }
};

