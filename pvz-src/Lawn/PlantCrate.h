#pragma once
#include <array>
#include <cstddef>
#include <random>

namespace PvZCustom {

struct PlantReward {
    int plantId;
    bool formerUpgrade;
};

// Every plant is an ordinary plant reward. The former-upgrade flag only
// changes its weight; it does not create a separate inventory/item category.
inline constexpr int PlantRewardWeight(bool formerUpgrade) {
    return formerUpgrade ? 1 : 3;
}

template<class It, class URNG>
inline int RollPlantReward(It first, It last, URNG& rng) {
    int total = 0;
    for (auto it = first; it != last; ++it)
        total += PlantRewardWeight(it->formerUpgrade);
    if (total <= 0) return -1;

    std::uniform_int_distribution<int> draw(1, total);
    int ticket = draw(rng);
    for (auto it = first; it != last; ++it) {
        ticket -= PlantRewardWeight(it->formerUpgrade);
        if (ticket <= 0) return it->plantId;
    }
    return -1;
}

} // namespace PvZCustom
