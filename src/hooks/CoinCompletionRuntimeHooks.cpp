#include "CoinCompletionRuntimeHooks.hpp"

#include <Geode/modify/GameStatsManager.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

namespace coin_completion {
int s_runSecretCoinCount = 0;
int s_runUserCoinCount = 0;
int s_lastCompletedSecretCoins = 0;
int s_lastCompletedUserCoins = 0;

void clearRunCoinState() {
    s_runSecretCoinCount = 0;
    s_runUserCoinCount = 0;
}

void logCompletedCoinRun(GJGameLevel *level) {
    if (level == nullptr) {
        return;
    }

    log::info("Completed level '{}' with {} secret coin(s) and {} user coin(s)",
              level->m_levelName, s_runSecretCoinCount, s_runUserCoinCount);
}

CompletedCoinCount getCompletedCoins() {
    if (s_lastCompletedSecretCoins > 0) {
        return {s_lastCompletedSecretCoins, StatKey::Coins};
    }

    return {s_lastCompletedUserCoins, StatKey::UserCoins};
}
} // namespace coin_completion

class $modify(CoinCompletionStatsManager, GameStatsManager) {
    void storeSecretCoin(char const *key) {
        log::info("Coin completion debug: storeSecretCoin '{}'",
                  key ? key : "<null>");
        ++coin_completion::s_runSecretCoinCount;
        GameStatsManager::storeSecretCoin(key);
    }

    void storeUserCoin(char const *key) {
        log::info("Coin completion debug: storeUserCoin '{}'",
                  key ? key : "<null>");
        ++coin_completion::s_runUserCoinCount;
        GameStatsManager::storeUserCoin(key);
    }

    void completedLevel(GJGameLevel *level) {
        log::info("Coin completion debug: completedLevel '{}'",
                  level != nullptr ? level->m_levelName : gd::string("<null>"));
        GameStatsManager::completedLevel(level);
        coin_completion::s_lastCompletedSecretCoins =
            coin_completion::s_runSecretCoinCount;
        coin_completion::s_lastCompletedUserCoins =
            coin_completion::s_runUserCoinCount;
        coin_completion::logCompletedCoinRun(level);
        coin_completion::clearRunCoinState();
    }
};

class $modify(CoinCompletionPlayLayer, PlayLayer) {
    void reset() {
        coin_completion::s_lastCompletedSecretCoins = 0;
        coin_completion::s_lastCompletedUserCoins = 0;
        coin_completion::clearRunCoinState();
    }

    void startGame() {
        reset();
        PlayLayer::startGame();
    }

    void resetLevel() {
        reset();
        PlayLayer::resetLevel();
    }

    void resetLevelFromStart() {
        reset();
        PlayLayer::resetLevelFromStart();
    }

    void fullReset() {
        reset();
        PlayLayer::fullReset();
    }

    void levelComplete() {
        log::info("Coin completion debug: PlayLayer::levelComplete");
        PlayLayer::levelComplete();
    }

    void onExit() {
        log::info("Coin completion debug: PlayLayer::onExit");
        coin_completion::clearRunCoinState();
        PlayLayer::onExit();
    }
};
