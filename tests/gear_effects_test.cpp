#include "GearEffects.h"
#include <cassert>
#include <cmath>
using namespace PvZCustom;

int main() {
    Inventory invalidInventory{};
    assert(!AddGear(invalidInventory, static_cast<Gear>(255)));
    assert(GearStarCount(invalidInventory, static_cast<Gear>(255)) == 0);
    assert(!AddActive(invalidInventory, static_cast<Active>(255)));
    assert(!Owns(invalidInventory, static_cast<Active>(255)));

    Inventory inv{};
    assert(GearEffects::StartSun(inv) == 50);
    assert(!GearEffects::PlantsAwake(inv, false));
    assert(!GearEffects::CanSpawnSmallNightSuns(inv, true));

    // Owning a gear is not enough: effects require equipment.
    assert(AddGear(inv, Gear::SunPlus));
    assert(GearEffects::StartSun(inv) == 50);
    inv.equippedGears[0] = static_cast<int>(Gear::SunPlus);
    assert(GearEffects::StartSun(inv) == 75);

    assert(AddGear(inv, Gear::GigaSun));
    inv.equippedGears[0] = static_cast<int>(Gear::GigaSun);
    assert(std::fabs(GearEffects::SunMultiplier(inv) - 1.5f) < 0.001f);

    assert(AddGear(inv, Gear::BigMoney));
    inv.equippedGears[0] = static_cast<int>(Gear::BigMoney);
    assert(std::fabs(GearEffects::RoundRewardMultiplier(inv) - 1.5f) < 0.001f);
    assert(std::fabs(GearEffects::CoinDropChanceMultiplier(inv) - 3.0f) < 0.001f);

    assert(AddGear(inv, Gear::Chocolate));
    assert(AddGear(inv, Gear::Chocolate));
    inv.equippedGears[0] = static_cast<int>(Gear::Chocolate);
    assert(GearEffects::ChocolateDropChanceMultiplier(inv) == 2.0f);
    assert(GearEffects::ChocolateDurationSeconds() == 30.0f);
    assert(GearEffects::ChocolatePlantMultiplier(true) == 1.5f);

    assert(AddGear(inv, Gear::EnergyDrink));
    inv.equippedGears[0] = static_cast<int>(Gear::EnergyDrink);
    assert(GearEffects::PlantsAwake(inv, false));
    assert(GearEffects::PlantsAwake(Inventory{}, true));

    assert(AddGear(inv, Gear::DeskLamp));
    inv.equippedGears[0] = static_cast<int>(Gear::DeskLamp);
    assert(GearEffects::CanSpawnSmallNightSuns(inv, true));
    assert(!GearEffects::CanSpawnSmallNightSuns(inv, false));

    assert(AddGear(inv, Gear::StartPlus));
    inv.equippedGears[0] = static_cast<int>(Gear::StartPlus);
    assert(GearEffects::ExtraSupportRows(inv, BoardLocation::Pool) == 3);
    assert(GearEffects::ExtraSupportRows(inv, BoardLocation::Roof) == 3);
    assert(GearEffects::ExtraSupportRows(inv, BoardLocation::Lawn) == 0);
}
