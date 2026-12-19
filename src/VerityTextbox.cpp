#include "VerityTextbox.hpp"

// ---- tweak these ----
static constexpr float TYPE_SPEED = 0.04f; // seconds per character
static const char* MESSAGE =
    "Heys it's me it's verity\n"
    "ask me anything I know\n"
    "about a million things\n"
    "I do everything";
// Text positions in textbox.png pixel space (1520x400)
static constexpr float NAME_X = 390.f, NAME_Y = 330.f, NAME_SCALE = 1.3f;
static constexpr float TEXT_X = 390.f, TEXT_Y = 235.f, TEXT_SCALE = 1.5f;
// ---------------------

VerityTextbox* VerityTextbox::create() {
    auto ret = new VerityTextbox();
    if (ret && ret->init()) { ret->autorelease(); return ret; }
    CC_SAFE_DELETE(ret);
    return nullptr;
}

bool VerityTextbox::init() {
    if (!CCLayerColor::initWithColor({0, 0, 0, 0})) return false;
    this->setTouchEnabled(true);
    this->setKeypadEnabled(true);
    this->runAction(CCFadeTo::create(0.2f, 110));

    auto win = CCDirector::get()->getWinSize();

    auto box = CCSprite::create("textbox.png"_spr);
    if (!box) return false;
    box->setScale(std::min(win.width * 0.9f / box->getContentWidth(), 1.f));
    box->setPosition({win.width / 2, 70.f});
    this->addChild(box);

    auto name = CCLabelBMFont::create("Verity", "bigFont.fnt");
    name->setAnchorPoint({0, 0.5f});
    name->setScale(NAME_SCALE);
    name->setPosition({NAME_X, NAME_Y});
    box->addChild(name);

    m_fullText = MESSAGE;
    m_label = CCLabelBMFont::create("", "chatFont.fnt");
    m_label->setAnchorPoint({0, 1.f});
    m_label->setScale(TEXT_SCALE);
    m_label->setPosition({TEXT_X, TEXT_Y});
    box->addChild(m_label);

    // pop-in animation
    float s = box->getScale();
    box->setScale(0.f);
    box->runAction(CCEaseBackOut::create(CCScaleTo::create(0.25f, s)));

    // start the typewriter once the box has popped in
    this->schedule(schedule_selector(VerityTextbox::tick), TYPE_SPEED, kCCRepeatForever, 0.3f);
    return true;
}

void VerityTextbox::tick(float) {
    if (m_shown >= m_fullText.size()) {
        this->finishTyping();
        return;
    }
    m_shown++;
    m_label->setString(m_fullText.substr(0, m_shown).c_str());
    if (m_shown >= m_fullText.size()) this->finishTyping();
}

void VerityTextbox::finishTyping() {
    this->unschedule(schedule_selector(VerityTextbox::tick));
    m_shown = m_fullText.size();
    m_label->setString(m_fullText.c_str());
    m_done = true;
}

void VerityTextbox::closeBox() {
    this->setTouchEnabled(false);
    this->setKeypadEnabled(false);
    this->runAction(CCSequence::create(
        CCFadeTo::create(0.15f, 0),
        CCCallFunc::create(this, callfunc_selector(VerityTextbox::removeFromParent)),
        nullptr
    ));
    for (auto child : CCArrayExt<CCNode*>(this->getChildren())) child->setVisible(false);
}

bool VerityTextbox::ccTouchBegan(CCTouch*, CCEvent*) {
    // tap once to skip the animation, tap again to close
    if (!m_done) this->finishTyping();
    else this->closeBox();
    return true; // swallow touches so nothing behind gets pressed
}

void VerityTextbox::registerWithTouchDispatcher() {
    CCTouchDispatcher::get()->addTargetedDelegate(this, -500, true);
}

void VerityTextbox::keyBackClicked() {
    this->closeBox();
}

void VerityTextbox::show() {
    CCScene::get()->addChild(this, 10000);
}
