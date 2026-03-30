#pragma once

#include <utility>
#include <vector>

#include <Geode/Enums.hpp>
#include <Geode/binding/CurrencyRewardLayer.hpp>
#include <Geode/binding/EndLevelLayer.hpp>
#include <Geode/modify/CurrencyRewardLayer.hpp>
#include <Geode/modify/EndLevelLayer.hpp>

#include "StatContainer.hpp"

using namespace geode::prelude;

class $modify(CoinAnimationCurrencyRewardLayer, CurrencyRewardLayer) {
    struct Fields {
        bool m_shouldAnimateCollectedCoins = false;
        bool m_removedCoinRowEmitter = false;
        std::vector<std::pair<cocos2d::CCNode *, cocos2d::CCSprite *>>
            m_replacementCoinParticleSprites;
    };

    bool init(int orbs, int stars, int moons, int diamonds,
              CurrencySpriteType demonKey, int keyCount,
              CurrencySpriteType shardType, int shardsCount,
              cocos2d::CCPoint position, CurrencyRewardType rewardType,
              float yOffset, float time);
    void update(float dt);
};
