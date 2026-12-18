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
    inv.equippedGears[0] = static_cast<int>(Gear::BigMoney);
    assert(RoundRewardBeforeRounding(inv) == 750.0f);

    int lawnCount = 0, poolCount = 0, roofCount = 0;
    for (int i = 0; i < 30000; ++i) {
        switch (RollBoardLocation(rng)) {
            case BoardLocation::Lawn: ++lawnCount; break;
            case BoardLocation::Pool: ++poolCount; break;
            case BoardLocation::Roof: ++roofCount; break;
        }
    }
    assert(lawnCount > 9500 && lawnCount < 10500);
    assert(poolCount > 9500 && poolCount < 10500);
    assert(roofCount > 9500 && roofCount < 10500);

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
    inv.equippedGears[0] = static_cast<int>(Gear::DeskLamp);
    int fullNightCount = 0;
    int ordinaryNightCount = 0;
    for (int i = 0; i < Samples; ++i) {
        const auto roll = RollSessionModifiers(inv, rng);
        assert(!(roll.fullNight && roll.night));
        fullNightCount += roll.fullNight ? 1 : 0;
        ordinaryNightCount += roll.night ? 1 : 0;
    }
    assert(fullNightCount > Samples * 0.045 && fullNightCount < Samples * 0.055);
    assert(ordinaryNightCount > Samples * 0.225 && ordinaryNightCount < Samples * 0.25);
}
