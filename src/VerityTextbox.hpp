#pragma once
#include <Geode/Geode.hpp>
using namespace geode::prelude;

class VerityTextbox : public CCLayerColor {
protected:
    CCLabelBMFont* m_label = nullptr;
    std::string m_fullText;
    size_t m_shown = 0;
    bool m_done = false;

    bool init() override;
    void tick(float dt);
    void finishTyping();
    void closeBox();

    bool ccTouchBegan(CCTouch*, CCEvent*) override;
    void registerWithTouchDispatcher() override;
    void keyBackClicked() override;

public:
    static VerityTextbox* create();
    void show();
};
