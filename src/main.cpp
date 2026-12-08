#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include "PanelTouchHandler.hpp"
#include <algorithm>
#include <cctype>
#include <string>
#include <vector>

using namespace geode::prelude;

struct Country {
    std::string search;
    std::string display;
};

static std::vector<Country> countries = {
    {"korea", "대한민국 • 한국어"},
    {"south korea", "대한민국 • 한국어"},
    {"japan", "日本 • 日本語"},
    {"japanese", "日本 • 日本語"},
    {"usa", "United States • English"},
    {"united states", "United States • English"},
    {"america", "United States • English"},
    {"france", "France • Français"},
    {"french", "France • Français"},
    {"germany", "Deutschland • Deutsch"},
    {"german", "Deutschland • Deutsch"},
    {"china", "中国 • 中文"},
    {"chinese", "中国 • 中文"}
};

static std::string lowerText(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(),
        [](unsigned char c) { return std::tolower(c); });
    return value;
}

class $modify(MyMenuLayer, MenuLayer) {
    struct Fields : TextInputDelegate {
        CCLabelBMFont* results = nullptr;
        CCLabelBMFont* selected = nullptr;
        std::string firstResult;

        void textChanged(CCTextInputNode* input) override {
            std::string query = lowerText(input->getString());
            std::string output;
            firstResult.clear();

            for (auto const& country : countries) {
                if (query.empty() ||
                    country.search.find(query) != std::string::npos) {

                    if (firstResult.empty())
                        firstResult = country.display;

                    if (!output.empty())
                        output += "\n";

                    output += country.display;
                }
            }

            if (output.empty())
                output = "No country found";

            if (results)
                results->setString(output.c_str());
        }
    };

    bool init() {
        if (!MenuLayer::init())
            return false;

        auto menu = this->getChildByID("bottom-menu");
        if (!menu) return true;

        auto sprite = CCSprite::createWithSpriteFrameName(
            "GJ_likeBtn_001.png"
        );
        if (!sprite) return true;

        auto button = CCMenuItemSpriteExtra::create(
            sprite, this,
            menu_selector(MyMenuLayer::onCustomMenu)
        );

        button->setID("gd-custom-menu-button"_spr);
        menu->addChild(button);
        menu->updateLayout();

        auto panel = CCLayerColor::create(
            ccc4(35, 45, 65, 245)
        );
        panel->setID("custom-menu-panel"_spr);
        panel->setContentSize({300.f, 230.f});

        auto win = CCDirector::sharedDirector()->getWinSize();
        panel->setPosition({
            (win.width - 300.f) / 2,
            (win.height - 230.f) / 2
        });

        auto title = CCLabelBMFont::create(
            "J.A.R.V.I.S. MENU v1.0.2", "bigFont.fnt"
        );
        title->setPosition({150.f, 205.f});
        title->setScale(0.48f);
        panel->addChild(title);

        auto languageButtonLabel = CCLabelBMFont::create(
            "LANGUAGE", "bigFont.fnt"
        );
        auto languageButton = CCMenuItemLabel::create(
            languageButtonLabel, this,
            menu_selector(MyMenuLayer::onLanguage)
        );
        auto languageMenu = CCMenu::create();
        languageMenu->setPosition({150.f, 165.f});
        languageMenu->addChild(languageButton);
        panel->addChild(languageMenu);

        auto popup = CCLayerColor::create(
            ccc4(25, 35, 55, 250), 280.f, 150.f
        );
        popup->setID("jarvis-language-popup");
        popup->setPosition({10.f, -160.f});

        auto searchTitle = CCLabelBMFont::create(
            "SEARCH YOUR COUNTRY", "bigFont.fnt"
        );
        searchTitle->setPosition({140.f, 128.f});
        searchTitle->setScale(0.40f);
        popup->addChild(searchTitle);

        auto input = CCTextInputNode::create(
            240.f, 25.f, "Search country...", "bigFont.fnt"
        );
        input->setPosition({140.f, 98.f});
        input->setDelegate(m_fields.self());
        popup->addChild(input);

        m_fields->results = CCLabelBMFont::create(
            "Korea, Japan, USA, France, Germany, China",
            "bigFont.fnt"
        );
        m_fields->results->setPosition({140.f, 62.f});
        m_fields->results->setScale(0.34f);
        popup->addChild(m_fields->results);

        auto selectLabel = CCLabelBMFont::create(
            "SELECT FIRST RESULT", "bigFont.fnt"
        );
        auto selectButton = CCMenuItemLabel::create(
            selectLabel, this,
            menu_selector(MyMenuLayer::onSelectCountry)
        );
        auto selectMenu = CCMenu::create();
        selectMenu->setPosition({140.f, 22.f});
        selectMenu->addChild(selectButton);
        popup->addChild(selectMenu);

        m_fields->selected = CCLabelBMFont::create(
            "Selected: None", "bigFont.fnt"
        );
        m_fields->selected->setPosition({140.f, 5.f});
        m_fields->selected->setScale(0.30f);
        popup->addChild(m_fields->selected);

        auto offSprite = CCSprite::createWithSpriteFrameName(
            "GJ_checkOff_001.png"
        );
        auto onSprite = CCSprite::createWithSpriteFrameName(
            "GJ_checkOn_001.png"
        );

        if (offSprite && onSprite) {
            auto toggle = CCMenuItemToggler::create(
                offSprite, onSprite, this,
                menu_selector(MyMenuLayer::onConfirm)
            );
            auto toggleMenu = CCMenu::create();
            toggleMenu->setPosition({265.f, 5.f});
            toggleMenu->addChild(toggle);
            popup->addChild(toggleMenu);
        }

        panel->addChild(popup, 5);
        panel->setVisible(false);
        this->addChild(panel, 100);

        auto touchHandler = PanelTouchHandler::create();
        if (touchHandler) {
            touchHandler->setPanel(panel);
            this->addChild(touchHandler, 101);
        }

        return true;
    }

    void onCustomMenu(CCObject*) {
        auto panel = this->getChildByID("custom-menu-panel"_spr);
        if (panel)
            panel->setVisible(!panel->isVisible());
    }

    void onLanguage(CCObject*) {
        auto panel = this->getChildByID("custom-menu-panel"_spr);
        if (!panel) return;

        auto popup = panel->getChildByID("jarvis-language-popup");
        if (!popup) return;

        popup->stopAllActions();

        if (popup->getPositionY() < -50.f) {
            popup->runAction(CCMoveTo::create(0.25f, {10.f, 10.f}));
        } else {
            popup->runAction(CCMoveTo::create(0.25f, {10.f, -160.f}));
        }
    }

    void onSelectCountry(CCObject*) {
        if (!m_fields->firstResult.empty()) {
            std::string text = "Selected: " + m_fields->firstResult;
            m_fields->selected->setString(text.c_str());
        }
    }

    void onConfirm(CCObject*) {
        log::info("Country selection confirmation toggled");
    }
};
