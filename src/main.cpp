#include <Geode/Geode.hpp>
#include <Geode/modify/CreatorLayer.hpp>
#include "VerityTextbox.hpp"

using namespace geode::prelude;

class $modify(VerityCreatorLayer, CreatorLayer) {
    bool init() {
        if (!CreatorLayer::init()) return false;

        auto menu = this->getChildByID("creator-buttons-menu");
        if (!menu) return true;

        auto spr = CCSprite::create("verityBtn.png"_spr);
        if (!spr) return true;

        auto btn = CCMenuItemSpriteExtra::create(
            spr, this, menu_selector(VerityCreatorLayer::onVerity)
        );
        btn->setID("verity-button"_spr);
        menu->addChild(btn);
        menu->updateLayout();
        return true;
    }

    void onVerity(CCObject*) {
        VerityTextbox::create()->show();
    }
};
