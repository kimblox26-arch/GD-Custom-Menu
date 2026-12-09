#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/ui/ScrollLayer.hpp>
#include "PanelTouchHandler.hpp"
#include <algorithm>
#include <cctype>
#include <string>
#include <vector>
#include <cmath>

using namespace geode::prelude;

struct Country {
    std::string search;
    std::string display;
};

static std::vector<Country> countries = {
    {"korea south korea korea", "대한민국 • 한국어"},
    {"japan japanese", "日本 • 日本語"},
    {"usa america united states", "United States • English"},
    {"uk england britain", "United Kingdom • English"},
    {"france french", "France • Français"},
    {"germany german", "Deutschland • Deutsch"},
    {"china chinese", "中国 • 中文"},
    {"spain spanish", "España • Español"},
    {"italy italian", "Italia • Italiano"},
    {"brazil portuguese", "Brasil • Português"},
    {"russia russian", "Россия • Русский"},
    {"india hindi", "भारत • हिन्दी"},
    {"indonesia indonesian", "Indonesia • Bahasa Indonesia"},
    {"vietnam vietnamese", "Việt Nam • Tiếng Việt"},
    {"thailand thai", "ประเทศไทย • ภาษาไทย"},
    {"turkey turkish", "Türkiye • Türkçe"},
    {"netherlands dutch", "Nederland • Nederlands"},
    {"poland polish", "Polska • Polski"},
    {"saudi arabia arabic", "السعودية • العربية"},
    {"canada", "Canada • English / Français"}
};

static std::string lowerText(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(),
        [](unsigned char c) { return std::tolower(c); });
    return value;
}

static CCDrawNode* makeCircle(bool selected) {
    auto node = CCDrawNode::create();
    node->setContentSize({24.f, 24.f});
    node->drawDot(
        {12.f, 12.f}, 8.f,
        selected ? ccColor4F{40.f / 255.f, 220.f / 255.f, 100.f / 255.f, 1.f}
                 : ccColor4F{230.f / 255.f, 55.f / 255.f, 55.f / 255.f, 1.f}
    );
    return node;
}

static CCDrawNode* makeGlobe() {
    auto node = CCDrawNode::create();
    node->setContentSize({34.f, 34.f});

    ccColor4F color = {0.35f, 0.85f, 1.f, 1.f};

    const float pi = 3.14159265f;
    const float radius = 13.f;

    for (int i = 0; i < 36; i++) {
        float a1 = (2.f * pi * i) / 36.f;
        float a2 = (2.f * pi * (i + 1)) / 36.f;

        CCPoint p1 = {17.f + radius * cosf(a1),
                      17.f + radius * sinf(a1)};
        CCPoint p2 = {17.f + radius * cosf(a2),
                      17.f + radius * sinf(a2)};

        node->drawSegment(p1, p2, 1.2f, color);
    }

    node->drawSegment({4.f, 17.f}, {30.f, 17.f}, 1.f, color);
    node->drawSegment({7.f, 10.f}, {27.f, 10.f}, 0.8f, color);
    node->drawSegment({7.f, 24.f}, {27.f, 24.f}, 0.8f, color);

    node->drawSegment({17.f, 4.f}, {17.f, 30.f}, 0.8f, color);
    node->drawSegment({12.f, 5.f}, {12.f, 29.f}, 0.7f, color);
    node->drawSegment({22.f, 5.f}, {22.f, 29.f}, 0.7f, color);

    return node;
}

class $modify(MyMenuLayer, MenuLayer) {
    struct Fields : TextInputDelegate {
        CCLabelBMFont* selectedLabel = nullptr;
        ScrollLayer* list = nullptr;
        std::vector<CCNode*> rows;
        std::vector<CCDrawNode*> indicators;
        std::string selectedCountry;

        void textChanged(CCTextInputNode* input) override {
            std::string query = lowerText(input->getString());

            for (size_t i = 0; i < rows.size(); i++) {
                bool match = query.empty() ||
                    countries[i].search.find(query) != std::string::npos ||
                    lowerText(countries[i].display).find(query)
                        != std::string::npos;

                rows[i]->setVisible(match);
            }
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

        auto win = CCDirector::sharedDirector()->getWinSize();

        // Main JARVIS panel
        auto panel = CCLayerColor::create(
            ccc4(25, 38, 58, 248), 250.f, 180.f
        );

        panel->setID("custom-menu-panel"_spr);
        panel->setPosition({
            (win.width - 250.f) / 2.f,
            (win.height - 180.f) / 2.f
        });

        auto title = CCLabelBMFont::create(
            "J.A.R.V.I.S.", "bigFont.fnt"
        );
        title->setPosition({125.f, 150.f});
        title->setScale(0.55f);
        panel->addChild(title);

        auto languageLabel = CCLabelBMFont::create(
            "LANGUAGE", "bigFont.fnt"
        );
        languageLabel->setPosition({85.f, 110.f});
        languageLabel->setScale(0.42f);
        panel->addChild(languageLabel);

        // Globe button
        auto globe = makeGlobe();
        auto globeButton = CCMenuItemSpriteExtra::create(
            globe, this,
            menu_selector(MyMenuLayer::onLanguage)
        );

        auto globeMenu = CCMenu::create();
        globeMenu->setPosition({210.f, 110.f});
        globeMenu->addChild(globeButton);
        panel->addChild(globeMenu);

        panel->setVisible(false);
        this->addChild(panel, 100);

        // Separate language window
        auto popup = CCLayerColor::create(
            ccc4(20, 30, 48, 252), 280.f, 260.f
        );

        popup->setID("jarvis-language-popup");
        popup->setPosition({
            (win.width - 280.f) / 2.f,
            win.height + 10.f
        });
        popup->setVisible(false);

        auto popupTitle = CCLabelBMFont::create(
            "LANGUAGE SELECT", "bigFont.fnt"
        );
        popupTitle->setPosition({140.f, 240.f});
        popupTitle->setScale(0.48f);
        popup->addChild(popupTitle);

        // Close button (top-right)
        auto closeLabel = CCLabelBMFont::create(
            "X", "bigFont.fnt"
        );
        auto closeButton = CCMenuItemSpriteExtra::create(
            closeLabel, this,
            menu_selector(MyMenuLayer::onCloseLanguage)
        );

        auto closeMenu = CCMenu::create();
        closeMenu->setPosition({260.f, 240.f});
        closeMenu->addChild(closeButton);
        popup->addChild(closeMenu);

        auto input = CCTextInputNode::create(
            230.f, 25.f, "Search country...", "bigFont.fnt"
        );
        input->setPosition({140.f, 210.f});
        input->setDelegate(m_fields.self());
        popup->addChild(input);

        // Scrollable country list
        auto scroll = ScrollLayer::create({260.f, 145.f});
        scroll->setPosition({10.f, 55.f});
        popup->addChild(scroll);

        m_fields->list = scroll;

        float rowHeight = 34.f;
        float totalHeight = rowHeight * countries.size();

        scroll->m_contentLayer->setContentSize({
            260.f, totalHeight
        });

        for (size_t i = 0; i < countries.size(); i++) {
            auto row = CCNode::create();
            row->setContentSize({260.f, rowHeight});

            row->setPosition({
                0.f,
                totalHeight - (i + 0.5f) * rowHeight
            });

            auto background = CCLayerColor::create(
                ccc4(45, 60, 82, 230), 260.f, 32.f
            );
            background->setAnchorPoint({0.5f, 0.5f});
            background->setPosition({130.f, 17.f});
            row->addChild(background);

            auto label = CCLabelBMFont::create(
                countries[i].display.c_str(), "bigFont.fnt"
            );
            label->setAnchorPoint({0.f, 0.5f});
            label->setPosition({12.f, 17.f});
            label->setScale(0.32f);
            row->addChild(label);

            auto indicator = makeCircle(false);

            auto selectButton = CCMenuItemSpriteExtra::create(
                indicator, this,
                menu_selector(MyMenuLayer::onSelectCountry)
            );
            selectButton->setTag(static_cast<int>(i));

            auto rowMenu = CCMenu::create();
            rowMenu->setPosition({238.f, 17.f});
            rowMenu->addChild(selectButton);
            row->addChild(rowMenu);

            m_fields->indicators.push_back(indicator);
            m_fields->rows.push_back(row);

            scroll->m_contentLayer->addChild(row);
        }

        auto selected = CCLabelBMFont::create(
            "Selected: None", "bigFont.fnt"
        );
        selected->setPosition({140.f, 28.f});
        selected->setScale(0.34f);
        popup->addChild(selected);

        m_fields->selectedLabel = selected;

        this->addChild(popup, 200);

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
        auto popup = this->getChildByID("jarvis-language-popup");
        if (!popup) return;

        auto win = CCDirector::sharedDirector()->getWinSize();

        popup->stopAllActions();

        if (!popup->isVisible()) {
            popup->setVisible(true);
            popup->setPosition({
                (win.width - 280.f) / 2.f,
                win.height + 10.f
            });

            popup->runAction(CCMoveTo::create(
                0.3f,
                {(win.width - 280.f) / 2.f,
                 (win.height - 260.f) / 2.f}
            ));
        } else {
            popup->runAction(CCSequence::create(
                CCMoveTo::create(
                    0.3f,
                    {(win.width - 280.f) / 2.f, win.height + 10.f}
                ),
                CCCallFunc::create(
                    this,
                    callfunc_selector(MyMenuLayer::hideLanguagePopup)
                ),
                nullptr
            ));
        }
    }

    void onCloseLanguage(CCObject*) {
        onLanguage(nullptr);
    }

    void hideLanguagePopup() {
        auto popup = this->getChildByID("jarvis-language-popup");
        if (popup)
            popup->setVisible(false);
    }

    void onSelectCountry(CCObject* sender) {
        int index = static_cast<CCNode*>(sender)->getTag();

        if (index < 0 || index >= static_cast<int>(countries.size()))
            return;

        m_fields->selectedCountry = countries[index].display;

        std::string text = "Selected: " + m_fields->selectedCountry;
        m_fields->selectedLabel->setString(text.c_str());

        for (size_t i = 0; i < m_fields->indicators.size(); i++) {
            auto indicator = m_fields->indicators[i];
            indicator->clear();

            bool selected = (static_cast<int>(i) == index);

            indicator->drawDot(
                {12.f, 12.f}, 8.f,
                selected ? ccColor4F{40.f / 255.f, 220.f / 255.f, 100.f / 255.f, 1.f}
                         : ccColor4F{230.f / 255.f, 55.f / 255.f, 55.f / 255.f, 1.f}
            );
        }
    }
};
