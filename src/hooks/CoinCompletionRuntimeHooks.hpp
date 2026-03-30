#pragma once

#include <Geode/Bindings.hpp>

namespace coin_completion {
struct CompletedCoinCount {
    int coins;
    StatKey coinType;
};

CompletedCoinCount getCompletedCoins();
} // namespace coin_completion
