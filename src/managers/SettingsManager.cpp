#include "SettingsManager.hpp"

using namespace geode::prelude;

bool Settings::shouldShowSecretCoinAnimations() {
    static bool value =
        (listenForSettingChanges<bool>(
             "show-secret-coin-animations",
             [](bool val) { value = std::move(val); }),
         getMod()->getSettingValue<bool>("show-secret-coin-animations"));
    return value;
}

bool Settings::shouldShowUserCoinAnimations() {
    static bool value =
        (listenForSettingChanges<bool>(
             "show-user-coin-animations",
             [](bool val) { value = std::move(val); }),
         getMod()->getSettingValue<bool>("show-user-coin-animations"));
    return value;
}
