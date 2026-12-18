#include "../pvz-src/Lawn/PlantCrate.h"
#include <cassert>
#include <cmath>
#include <random>
#include <vector>

int main() {
    using namespace PvZCustom;

    // Plant crate: equal probability across every catalog entry.
    const std::vector<PlantReward> pool{{1}, {2}, {3}, {4}, {5}};
    std::mt19937 rng(42);
    int counts[5]{};
    for (int i = 0; i < 500000; ++i) {
        const int id = RollPlantReward(pool.begin(), pool.end(), rng);
        assert(id >= 1 && id <= 5);
        ++counts[id - 1];
    }
    for (int count : counts) {
        const double share = static_cast<double>(count) / 500000.0;
        assert(share > 0.195 && share < 0.205);
    }
    assert(RollPlantReward(pool.begin(), pool.begin(), rng) == -1);

    // START PLUS adds rows only on the pool and roof, never starting sun.
    Inventory inv;
    assert(StartSunCount(inv) == 50);
    assert(AddGear(inv, Gear::StartPlus));
    assert(AddGear(inv, Gear::StartPlus));
    assert(AddGear(inv, Gear::StartPlus));
    assert(!AddGear(inv, Gear::StartPlus));
    assert(StartPlusExtraRows(inv, BoardLocation::Pool) == 3);
    assert(StartPlusExtraRows(inv, BoardLocation::Roof) == 3);
    assert(StartPlusExtraRows(inv, BoardLocation::Lawn) == 0);
    assert(StartSunCount(inv) == 50);
    assert(GearStarCount(inv, Gear::StartPlus) == 3);

    // Only Sun Plus affects starting sun.
    assert(AddGear(inv, Gear::SunPlus));
    assert(StartSunCount(inv) == 75);
    assert(!AddGear(inv, Gear::SunPlus));

    // Active items are unique and independent from gear equipment slots.
    assert(AddActive(inv, Active::Oil));
    assert(!AddActive(inv, Active::Oil));
    assert(EquipActive(inv, static_cast<int>(Active::Oil)));
    assert(inv.equippedActive == static_cast<int>(Active::Oil));

    // Gear duplicates stack, but the same gear cannot occupy two slots.
    assert(EquipGear(inv, 0, static_cast<int>(Gear::StartPlus)));
    assert(!EquipGear(inv, 1, static_cast<int>(Gear::StartPlus)));
    assert(GearSlotCount(inv) == 1);
    assert(AddGear(inv, Gear::ExtraGearSlot));
    assert(AddGear(inv, Gear::ExtraGearSlot));
    assert(GearSlotCount(inv) == 3);
}
