#pragma once
#include <random>

namespace PvZCustom {

struct PlantReward { int plantId; };

// Uniform draw: every entry in the supplied unlocked-plant catalog has
// exactly the same chance, including plants that used to be upgrades.
template<class It, class URNG>
inline int RollPlantReward(It first, It last, URNG& rng) {
    const auto count = static_cast<int>(last - first);
    if (count <= 0) return -1;
    std::uniform_int_distribution<int> draw(0, count - 1);
    return (first + draw(rng))->plantId;
}

} // namespace PvZCustom
