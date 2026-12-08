#pragma once

#include <Geode/Geode.hpp>
#include <Geode/cocos/touch_dispatcher/CCTouchDispatcher.h>
#include <Geode/cocos/touch_dispatcher/CCTouch.h>
#include <Geode/cocos/touch_dispatcher/CCTouchDelegateProtocol.h>
#include <algorithm>

using namespace geode::prelude;

class PanelTouchHandler : public CCNode, public CCTouchDelegate {
protected:
    CCNode* m_panel = nullptr;
    CCPoint m_startTouch;
    CCPoint m_startPosition;
    CCSize m_startSize;
    int m_mode = 0;

public:
    static PanelTouchHandler* create() {
        auto ret = new PanelTouchHandler();
        if (ret && ret->init()) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }

    bool init() {
        return CCNode::init();
    }

    void setPanel(CCNode* panel) {
        m_panel = panel;
    }

    void onEnter() override {
        CCNode::onEnter();
        CCTouchDispatcher::get()->addTargetedDelegate(
            this, -128, true
        );
    }

    void onExit() override {
        CCTouchDispatcher::get()->removeDelegate(this);
        CCNode::onExit();
    }

    bool ccTouchBegan(CCTouch* touch, CCEvent*) override {
        if (!m_panel || !m_panel->isVisible())
            return false;

        CCPoint point = m_panel->convertToNodeSpace(
            touch->getLocation()
        );

        CCSize size = m_panel->getContentSize();
        m_mode = 0;

        if (point.x >= size.width - 32.f &&
            point.x <= size.width &&
            point.y >= 0.f &&
            point.y <= 32.f) {
            m_mode = 2;
        }
        else if (point.y >= size.height - 42.f &&
                 point.y <= size.height) {
            m_mode = 1;
        }

        if (m_mode == 0)
            return false;

        m_startTouch = touch->getLocation();
        m_startPosition = m_panel->getPosition();
        m_startSize = size;

        return true;
    }

    void ccTouchMoved(CCTouch* touch, CCEvent*) override {
        if (!m_panel || m_mode == 0)
            return;

        CCPoint delta = touch->getLocation() - m_startTouch;

        if (m_mode == 1) {
            m_panel->setPosition(m_startPosition + delta);
        }
        else if (m_mode == 2) {
            float width = std::max(
                220.f, m_startSize.width + delta.x
            );

            float height = std::max(
                160.f, m_startSize.height - delta.y
            );

            m_panel->setContentSize({width, height});
        }
    }

    void ccTouchEnded(CCTouch*, CCEvent*) override {
        m_mode = 0;
    }

    void ccTouchCancelled(CCTouch*, CCEvent*) override {
        m_mode = 0;
    }
};
