#include "GearEffects.h"
#include <cassert>
#include <cmath>
using namespace PvZCustom;

int main() {
    Inventory inv{};
    assert(GearEffects::StartSun(inv) == 50);
    assert(GearEffects::SunMultiplier(inv) == 1.0f);
    assert(GearEffects::RoundRewardMultiplier(inv) == 1.0f);
    assert(GearEffects::CoinDropChanceMultiplier(inv) == 1.0f);
    assert(!GearEffects::PlantsAwake(inv, false));
    assert(!GearEffects::CanSpawnSmallNightSuns(inv, true));

    assert(AddGear(inv, Gear::SunPlus));
    assert(GearEffects::StartSun(inv) == 75);
    assert(AddGear(inv, Gear::GigaSun));
    assert(std::fabs(GearEffects::SunMultiplier(inv) - 1.5f) < 0.001f);
    assert(AddGear(inv, Gear::BigMoney));
    assert(std::fabs(GearEffects::RoundRewardMultiplier(inv) - 1.5f) < 0.001f);
    assert(std::fabs(GearEffects::CoinDropChanceMultiplier(inv) - 3.0f) < 0.001f);

    assert(AddGear(inv, Gear::Chocolate));
    assert(GearEffects::ChocolateDropChanceMultiplier(inv) == 1.0f);
    assert(AddGear(inv, Gear::Chocolate));
    assert(GearEffects::ChocolateDropChanceMultiplier(inv) == 2.0f);
    assert(GearEffects::ChocolateDurationSeconds() == 30.0f);
    assert(GearEffects::ChocolatePlantMultiplier(true) == 1.5f);

    assert(AddGear(inv, Gear::EnergyDrink));
    assert(GearEffects::PlantsAwake(inv, false));
    assert(GearEffects::PlantsAwake(Inventory{}, true));

    assert(AddGear(inv, Gear::DeskLamp));
    assert(GearEffects::CanSpawnSmallNightSuns(inv, true));
    assert(!GearEffects::CanSpawnSmallNightSuns(inv, false));

    assert(AddGear(inv, Gear::StartPlus));
    assert(GearEffects::ExtraSupportRows(inv, BoardLocation::Pool) == 3);
    assert(GearEffects::ExtraSupportRows(inv, BoardLocation::Roof) == 3);
    assert(GearEffects::ExtraSupportRows(inv, BoardLocation::Lawn) == 0);
    assert(GearEffects::SeedSlots(inv) == 6);
    assert(GearEffects::GearSlots(inv) == 1);
}
