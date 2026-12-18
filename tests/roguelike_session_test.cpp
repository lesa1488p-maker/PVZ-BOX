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
    int noLampFullNight = 0;
    int noLampNight = 0;
    int fogCount = 0;
    int gigaCount = 0;
    constexpr int Samples = 200000;
    for (int i = 0; i < Samples; ++i) {
        const auto roll = RollSessionModifiers(noLamp, rng);
        noLampFullNight += roll.fullNight ? 1 : 0;
        noLampNight += roll.night ? 1 : 0;
        fogCount += roll.fog ? 1 : 0;
        gigaCount += roll.giga ? 1 : 0;
    }
    assert(noLampFullNight == 0);
    assert(noLampNight > Samples * 0.23 && noLampNight < Samples * 0.27);
    assert(fogCount > Samples * 0.14 && fogCount < Samples * 0.16);
    assert(gigaCount > Samples * 0.09 && gigaCount < Samples * 0.11);

    assert(AddGear(inv, Gear::DeskLamp));
    for (int i = 0; i < 1000; ++i) {
        const auto roll = RollSessionModifiers(inv, rng);
        assert(!(roll.fullNight && roll.night));
    }
}
