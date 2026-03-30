#include "StatContainer.hpp"

void StatContainer::init(float animationDelay, const char *sprite,
                         bool isSpritesheet, const char *text,
                         float spriteScale, float offsetX, float labelOffsetX) {
    setContentHeight(30.f);
    setVisible(false);

    runAction(CCSequence::create(
        CCDelayTime::create(animationDelay), CallFuncExt::create([this] {
            setScale(getScale() * 3.f);
            setPosition(getPosition() + ccp(50, -20));
        }),
        CCShow::create(), CallFuncExt::create([this] {
            runAction(CCSpawn::create(
                CCEaseBounceOut::create(
                    CCScaleTo::create(0.3f, getScale() / 3.f)),
                CCEaseBounceOut::create(CCMoveBy::create(0.3f, {-50, 20})),
                nullptr));
        }),
        nullptr));

    auto *const icon = isSpritesheet
                           ? CCSprite::createWithSpriteFrameName(sprite)
                           : CCSprite::create(sprite);
    if (icon == nullptr) {
        return;
    }

    icon->setAnchorPoint({1.f, 0.5f});
    icon->setScale(spriteScale);
    icon->setPosition({offsetX, getContentHeight() / 2.f});
    icon->setOpacity(0);
    addChild(icon);

    auto lbl = CCLabelBMFont::create(text, "bigFont.fnt");
    if (lbl == nullptr) {
        return;
    }

    lbl->setAnchorPoint({1.f, 0.5f});
    lbl->setPosition(
        {-icon->getScaledContentWidth() - 1.f + offsetX + labelOffsetX,
         getContentHeight() / 2.f});
    lbl->limitLabelWidth(40.f, 0.7f, 0.f);
    lbl->setOpacity(0);

    addChild(lbl);

    icon->runAction(CCSequence::create(CCDelayTime::create(animationDelay),
                                       CCFadeIn::create(0.3f), nullptr));

    lbl->runAction(CCSequence::create(CCDelayTime::create(animationDelay),
                                      CCFadeIn::create(0.3f), nullptr));
};

StatContainer *StatContainer::create(float animationDelay, const char *sprite,
                                     bool isSpritesheet, const char *text,
                                     float spriteScale, float offsetX,
                                     float labelOffsetX) {
    auto ret = new StatContainer();

    ret->init(animationDelay, sprite, isSpritesheet, text, spriteScale, offsetX,
              labelOffsetX);
    ret->autorelease();

    return ret;
};