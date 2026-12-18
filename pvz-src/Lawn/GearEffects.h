#pragma once

#include "CustomItems.h"
#include <algorithm>
#include <cstdint>

namespace PvZCustom {

// Pure gear-effect rules. The game loop/UI must call these helpers; this file
// deliberately does not pretend to spawn suns, coins, or chocolate by itself.
struct GearEffects {
    static bool Has(const Inventory& inv, Gear gear) {
        const auto i = static_cast<std::size_t>(gear);
        return i < inv.gearCopies.size() && inv.gearCopies[i] > 0;
    }

    static int Copies(const Inventory& inv, Gear gear) {
        const auto i = static_cast<std::size_t>(gear);
        return i < inv.gearCopies.size() ? std::min<int>(inv.gearCopies[i], MaxGearCopies(gear)) : 0;
    }

    static float SunMultiplier(const Inventory& inv) {
        return Has(inv, Gear::GigaSun) ? 1.5f : 1.0f;
    }

    static float RoundRewardMultiplier(const Inventory& inv) {
        return Has(inv, Gear::BigMoney) ? 1.5f : 1.0f;
    }

    static float CoinDropChanceMultiplier(const Inventory& inv) {
        return Has(inv, Gear::BigMoney) ? 3.0f : 1.0f;
    }

    // The second Chocolate copy doubles the first copy's drop chance.
    static float ChocolateDropChanceMultiplier(const Inventory& inv) {
        return Copies(inv, Gear::Chocolate) >= 2 ? 2.0f :
               Copies(inv, Gear::Chocolate) == 1 ? 1.0f : 0.0f;
    }

    static float ChocolatePlantMultiplier(bool chocolateActive) {
        return chocolateActive ? 1.5f : 1.0f;
    }

    static constexpr float ChocolateDurationSeconds() { return 30.0f; }

    static bool PlantsAwake(const Inventory& inv, bool fullNight) {
        return fullNight || Has(inv, Gear::EnergyDrink);
    }

    static bool CanSpawnSmallNightSuns(const Inventory& inv, bool isNight) {
        return isNight && Has(inv, Gear::DeskLamp);
    }

    static int StartSun(const Inventory& inv) {
        return StartSunCount(inv);
    }

    static int SeedSlots(const Inventory& inv) {
        return SeedSlotCount(inv);
    }

    static int GearSlots(const Inventory& inv) {
        return GearSlotCount(inv);
    }

    static int ExtraSupportRows(const Inventory& inv, BoardLocation location) {
        return StartPlusExtraRows(inv, location);
    }
};

} // namespace PvZCustom
