#include "GearEffects.h"
#include "RoguelikeSession.h"
#include <cassert>
#include <random>
using namespace PvZCustom;

int main() {
    Inventory inv{};
    std::mt19937 rng(12345);
    SessionModifiers mods{};
    assert(!RollGigaZombie(mods, rng));
    mods.giga = true;
    for (int i = 0; i < 100; ++i) {
        const bool rolled = RollGigaZombie(mods, rng);
        (void)rolled;
    }
    assert(SessionRoundCount == 25);
    assert(SessionBossRound == 25);
    assert(IsBossRound(25));
    assert(!IsBossRound(24));
    assert(RoundRewardBeforeRounding(inv) == 500.0f);
    assert(AddGear(inv, Gear::BigMoney));
    assert(RoundRewardBeforeRounding(inv) == 750.0f);

    Inventory noLamp{};
    for (int i = 0; i < 1000; ++i) {
        const auto roll = RollSessionModifiers(noLamp, rng);
        assert(!roll.fullNight);
    }
    assert(AddGear(inv, Gear::DeskLamp));
    for (int i = 0; i < 1000; ++i) {
        const auto roll = RollSessionModifiers(inv, rng);
        assert(!(roll.fullNight && roll.night));
    }
}
