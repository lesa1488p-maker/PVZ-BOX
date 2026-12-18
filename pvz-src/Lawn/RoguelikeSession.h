#pragma once

#include "GearEffects.h"
#include <random>

namespace PvZCustom {

struct SessionModifiers {
    bool night = false;
    bool fog = false;
    bool fullNight = false;
    bool giga = false;
};

template<class URNG>
inline SessionModifiers RollSessionModifiers(const Inventory& inventory, URNG& rng) {
    std::bernoulli_distribution nightRoll(0.25);
    std::bernoulli_distribution fogRoll(0.15);
    std::bernoulli_distribution fullNightRoll(0.05);
    std::bernoulli_distribution gigaRoll(0.10);

    SessionModifiers result;
    result.fullNight = GearEffects::Has(inventory, Gear::DeskLamp) && fullNightRoll(rng);
    result.night = !result.fullNight && nightRoll(rng);
    result.fog = fogRoll(rng);
    result.giga = gigaRoll(rng);
    return result;
}

template<class URNG>
inline bool RollGigaZombie(const SessionModifiers& modifiers, URNG& rng) {
    if (!modifiers.giga) return false;
    std::bernoulli_distribution gigaZombieRoll(0.20);
    return gigaZombieRoll(rng);
}

inline constexpr int SessionRoundCount = 25;
inline constexpr int SessionBossRound = 25;
inline constexpr int BaseRoundReward = 500;

inline bool IsBossRound(int roundNumber) {
    return roundNumber == SessionBossRound;
}

inline float RoundRewardBeforeRounding(const Inventory& inventory) {
    return static_cast<float>(BaseRoundReward) * GearEffects::RoundRewardMultiplier(inventory);
}

} // namespace PvZCustom
