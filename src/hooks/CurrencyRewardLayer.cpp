#include "CurrencyRewardLayer.hpp"

#include <cmath>
#include <limits>

#include <Geode/Bindings.hpp>

#include "../managers/SettingsManager.hpp"
#include "CoinCompletionRuntimeHooks.hpp"

using namespace geode::prelude;

namespace {
bool shouldAnimateCollectedCoins(
    coin_completion::CompletedCoinCount const &completedCoins) {
    if (completedCoins.coins <= 0) {
        return false;
    }

    return completedCoins.coinType == StatKey::Coins
               ? Settings::shouldShowSecretCoinAnimations()
               : Settings::shouldShowUserCoinAnimations();
}

char const *getCollectedCoinSpriteFrameName(StatKey coinType) {
    return coinType == StatKey::Coins ? "GJ_coinsIcon_001.png"
                                      : "GJ_coinsIcon2_001.png";
}

// recolor sunray effects for coin particles //
void tintBurstNodeWhite(CCNode *node) {
    if (node == nullptr) {
        return;
    }

    node->setVisible(true);

    if (auto *const sprite = geode::cast::typeinfo_cast<CCSprite *>(node)) {
        sprite->setColor(ccc3(255, 255, 255));
        sprite->setOpacity(255);
    } else if (auto *const label =
                   geode::cast::typeinfo_cast<CCLabelBMFont *>(node)) {
        label->setColor(ccc3(255, 255, 255));
        label->setOpacity(255);
    } else if (auto *const particle =
                   geode::cast::typeinfo_cast<CCParticleSystemQuad *>(node)) {
        particle->setStartColor({1.f, 1.f, 1.f, 1.f});
        particle->setEndColor({1.f, 1.f, 1.f, 1.f});
        particle->setStartColorVar({0.f, 0.f, 0.f, 0.f});
        particle->setEndColorVar({0.f, 0.f, 0.f, 0.f});
        particle->setOpacity(255);
    }

    if (auto *const partAnimSprite =
            geode::cast::typeinfo_cast<CCPartAnimSprite *>(node)) {
        if (partAnimSprite->m_spriteParts != nullptr) {
            for (unsigned int index = 0;
                 index < partAnimSprite->m_spriteParts->count(); ++index) {
                auto *const part = geode::cast::typeinfo_cast<CCSpritePart *>(
                    partAnimSprite->m_spriteParts->objectAtIndex(index));
                if (part != nullptr) {
                    part->setVisible(true);
                    part->setColor(ccc3(255, 255, 255));
                    part->setOpacity(255);
                }
            }
        }
    }

    if (auto *const children = node->getChildren()) {
        for (unsigned int index = 0; index < children->count(); ++index) {
            tintBurstNodeWhite(geode::cast::typeinfo_cast<CCNode *>(
                children->objectAtIndex(index)));
        }
    }
}

void hideCoinBurstEffects(CCSprite *sprite) {
    if (sprite == nullptr)
        return;

    if (auto *const currencySprite =
            geode::cast::typeinfo_cast<CurrencySprite *>(sprite)) {
        if (currencySprite->m_burstSprite != nullptr) {
            tintBurstNodeWhite(currencySprite->m_burstSprite);
        }
        if (currencySprite->m_particleSystem != nullptr) {
            tintBurstNodeWhite(currencySprite->m_particleSystem);
        }
    }
}

// where even is this particle stored in the scene //
bool removeClosestParticleEmitterOnYAxis(CCNode *rootNode, CCNode *targetNode) {
    if (rootNode == nullptr || targetNode == nullptr) {
        return false;
    }

    auto *const children = rootNode->getChildren();
    if (children == nullptr) {
        return false;
    }

    auto *closestParticle = static_cast<CCParticleSystemQuad *>(nullptr);
    float closestDistance = std::numeric_limits<float>::max();
    auto const targetWorldPosition =
        targetNode->convertToWorldSpace(CCPointZero);

    for (unsigned int index = 0; index < children->count(); ++index) {
        auto *const particle =
            geode::cast::typeinfo_cast<CCParticleSystemQuad *>(
                children->objectAtIndex(index));
        if (particle == nullptr) {
            continue;
        }

        auto const particleWorldPosition =
            particle->convertToWorldSpace(CCPointZero);
        auto const yDistance =
            std::abs(particleWorldPosition.y - targetWorldPosition.y);
        if (yDistance < closestDistance) {
            closestDistance = yDistance;
            closestParticle = particle;
        }
    }

    if (closestParticle == nullptr) {
        return false;
    }

    closestParticle->stopSystem();
    closestParticle->removeFromParentAndCleanup(true);
    return true;
}

void hideOriginalParticleVisual(CCSprite *sprite) {
    if (sprite == nullptr) {
        return;
    }

    sprite->setVisible(false);

    if (auto *const children = sprite->getChildren()) {
        for (unsigned int index = 0; index < children->count(); ++index) {
            auto *const child = geode::cast::typeinfo_cast<CCNode *>(
                children->objectAtIndex(index));
            if (auto *const particle =
                    geode::cast::typeinfo_cast<CCParticleSystemQuad *>(child)) {
                particle->stopSystem();
            }
            child->setVisible(false);
        }
    }

    if (auto *const partAnimSprite =
            geode::cast::typeinfo_cast<CCPartAnimSprite *>(sprite)) {
        if (partAnimSprite->m_spriteParts != nullptr) {
            for (unsigned int index = 0;
                 index < partAnimSprite->m_spriteParts->count(); ++index) {
                auto *const part = geode::cast::typeinfo_cast<CCSpritePart *>(
                    partAnimSprite->m_spriteParts->objectAtIndex(index));
                if (part == nullptr) {
                    continue;
                }

                part->setVisible(false);
                part->setOpacity(0);
                part->setScale(0.f);
            }
        }
    }

    hideCoinBurstEffects(sprite);
}

bool isSpawnedParticle(CCObject *object, CurrencyRewardLayer *layer) {
    auto *const currencySprite =
        geode::cast::typeinfo_cast<CurrencySprite *>(object);
    if (currencySprite == nullptr || layer->m_moonsSprite == nullptr ||
        currencySprite == layer->m_moonsSprite) {
        return false;
    }

    return currencySprite->m_spriteType == CurrencySpriteType::Moon;
}

void clearReplacementCoinParticleSprites(
    CoinAnimationCurrencyRewardLayer *layer) {
    auto &replacementSprites =
        layer->m_fields->m_replacementCoinParticleSprites;
    for (auto &[originalNode, replacementSprite] : replacementSprites) {
        static_cast<void>(originalNode);
        if (replacementSprite != nullptr) {
            replacementSprite->removeFromParentAndCleanup(true);
        }
    }
    replacementSprites.clear();
}

void replaceSpawnedParticleFrames(CoinAnimationCurrencyRewardLayer *layer,
                                  CCSprite *replacementSprite) {
    if (layer->m_objects == nullptr || replacementSprite == nullptr ||
        replacementSprite->displayFrame() == nullptr) {
        return;
    }

    clearReplacementCoinParticleSprites(layer);

    for (unsigned int index = 0; index < layer->m_objects->count(); ++index) {
        auto *const object = layer->m_objects->objectAtIndex(index);
        if (!isSpawnedParticle(object, layer))
            continue;

        auto *const sprite = geode::cast::typeinfo_cast<CCSprite *>(object);
        if (sprite != nullptr) {
            auto *const parent = sprite->getParent();
            auto *const coinSprite = CCSprite::createWithSpriteFrame(
                replacementSprite->displayFrame());
            if (parent == nullptr || coinSprite == nullptr) {
                continue;
            }

            coinSprite->setAnchorPoint(sprite->getAnchorPoint());
            coinSprite->setPosition(sprite->getPosition());
            coinSprite->setScale(sprite->getScale() * 1.2f);
            coinSprite->setRotation(sprite->getRotation());
            coinSprite->setVisible(true);
            coinSprite->setOpacity(255);
            coinSprite->setColor(ccc3(255, 255, 255));

            parent->addChild(coinSprite, sprite->getZOrder());
            layer->m_fields->m_replacementCoinParticleSprites.emplace_back(
                sprite, coinSprite);

            hideOriginalParticleVisual(sprite);
        }
    }
}
} // namespace

bool CoinAnimationCurrencyRewardLayer::init(
    int orbs, int stars, int moons, int diamonds, CurrencySpriteType demonKey,
    int keyCount, CurrencySpriteType shardType, int shardsCount,
    cocos2d::CCPoint position, CurrencyRewardType rewardType, float yOffset,
    float time) {
    m_fields->m_shouldAnimateCollectedCoins = false;
    m_fields->m_removedCoinRowEmitter = false;
    clearReplacementCoinParticleSprites(this);

    auto const completedCoins = coin_completion::getCompletedCoins();
    auto const shouldAnimateCoins = shouldAnimateCollectedCoins(completedCoins);
    auto hijackCurrencySpriteType = CurrencySpriteType::Moon;
    if (shouldAnimateCoins) {
        // Hijack an unused reward row to animate collected coin sprites.
        if (stars > 0) {
            moons = 1;
        } else {
            hijackCurrencySpriteType = CurrencySpriteType::Star;
            stars = 1;
        }
    }

    if (!CurrencyRewardLayer::init(orbs, stars, moons, diamonds, demonKey,
                                   keyCount, shardType, shardsCount, position,
                                   rewardType, yOffset, time)) {
        return false;
    }

    if (!shouldAnimateCoins) {
        return true;
    }

    m_fields->m_shouldAnimateCollectedCoins = true;

    auto *const gameStatsManager = GameStatsManager::get();
    auto const totalCoins =
        gameStatsManager->getStatFromKey(completedCoins.coinType);
    CCLabelBMFont *statLabel = nullptr;
    CCSprite *statSprite = nullptr;
    if (hijackCurrencySpriteType == CurrencySpriteType::Moon) {
        m_moons = totalCoins - completedCoins.coins;
        statLabel = m_moonsLabel;
        statSprite = m_moonsSprite;
    } else {
        m_stars = totalCoins - completedCoins.coins;
        statLabel = m_starsLabel;
        statSprite = m_starsSprite;
    }

    statLabel->setString(
        CCString::createWithFormat("%i", m_moons)->getCString());
    statLabel->stopAllActions(); // prevent blue coloring
    statLabel->setColor(ccc3(255, 255, 255));

    auto *const coinSprite = CCSprite::createWithSpriteFrameName(
        getCollectedCoinSpriteFrameName(completedCoins.coinType));
    auto const coinParticleCount = completedCoins.coins - 1;
    if (coinParticleCount > 0) {
        createObjects(hijackCurrencySpriteType, coinParticleCount,
                      ccpAdd(CCPointZero, ccp(400.f, -2000.f)), 0);
        replaceSpawnedParticleFrames(this, coinSprite);
    }

    if (statSprite != nullptr && coinSprite != nullptr) {
        statSprite->setDisplayFrame(coinSprite->displayFrame());
        statSprite->setScale(1.0f);
        hideCoinBurstEffects(statSprite);
    }

    return true;
}

void CoinAnimationCurrencyRewardLayer::update(float dt) {
    CurrencyRewardLayer::update(dt);

    if (!m_fields->m_shouldAnimateCollectedCoins) {
        return;
    }

    if (m_fields->m_removedCoinRowEmitter) {
        return;
    }

    auto *const rootNode =
        m_mainNode != nullptr ? m_mainNode : static_cast<CCNode *>(this);
    m_fields->m_removedCoinRowEmitter =
        removeClosestParticleEmitterOnYAxis(rootNode, m_moonsSprite);
}

// Show collected coins on level complete page //
class $modify(CoinAnimationEndLevelLayer, EndLevelLayer) {
    void showLayer(bool p0) {
        EndLevelLayer::showLayer(p0);

        auto const completedCoins = coin_completion::getCompletedCoins();
        if (!shouldAnimateCollectedCoins(completedCoins)) {
            return;
        }

        auto delay =
            GameManager::get()->getGameVariable("0168") ? 0.0001f : 0.7f;
        if (m_coinsToAnimate != nullptr) {
            delay = m_coinsToAnimate->count() * 0.35f;
        }

        auto coinStat = StatContainer::create(
            delay, getCollectedCoinSpriteFrameName(completedCoins.coinType),
            true,
            CCString::createWithFormat("+%i", completedCoins.coins)
                ->getCString(),
            1.25f, -5.f, -6.f);
        m_mainLayer->addChild(coinStat);

        coinStat->setPosition(CCDirector::get()->getWinSize() / 2.f +
                              ccp(156.f, -77.f));
    }
};
