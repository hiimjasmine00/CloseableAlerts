#include <Geode/modify/FLAlertLayer.hpp>

using namespace geode::prelude;

class $modify(CAAlertLayer, FLAlertLayer) {
    struct Fields {
        bool m_overrideBack = false;
    };

    static void onModify(ModifyBase<ModifyDerive<CAAlertLayer, FLAlertLayer>>& self) {
        (void)self.setHookPriority("FLAlertLayer::keyBackClicked", Priority::Replace);
    }

    bool init(
        FLAlertLayerProtocol* delegate, char const* title, std::string desc,
        char const* btn1, char const* btn2, float width, bool scroll, float height, float textScale
    ) {
        if (!FLAlertLayer::init(delegate, title, desc, btn1, btn2, width, scroll, height, textScale)) return false;

        m_fields->m_overrideBack = true;

        auto closeSprite = CCSprite::createWithSpriteFrameName("GJ_closeBtn_001.png");
        closeSprite->setScale(0.8f);

        auto closeButton = CCMenuItemSpriteExtra::create(closeSprite, this, menu_selector(CAAlertLayer::onCloseButton));
        closeButton->setPosition(m_buttonMenu->convertToNodeSpace(
            CCDirector::get()->getWinSize() / 2.0f + CCSize { -width / 2.0f + 5.0f, m_height / 2.0f - 5.0f }));
        closeButton->setID("close-button"_spr);
        m_buttonMenu->addChild(closeButton);

        return true;
    }

    void onCloseButton(CCObject*) {
        setKeypadEnabled(false);
        setKeyboardEnabled(false);
        CCTouchDispatcher::get()->unregisterForcePrio(this);
        removeFromParentAndCleanup(true);
    }

    void keyBackClicked() {
        if (m_fields->m_overrideBack) onCloseButton(nullptr);
        else FLAlertLayer::keyBackClicked();
    }
};
