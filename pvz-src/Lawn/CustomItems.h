#pragma once
#include <array>
#include <algorithm>
#include <cstdint>
#include <random>

namespace PvZCustom {
enum class Gear : uint8_t { DeskLamp, SunPlus, GigaSun, ExtraSeedSlot, Chocolate, BigMoney, StartPlus, EnergyDrink, ExtraGearSlot, Count };
enum class Active : uint8_t { Oil, IceShroom, BowlingNut, Hammer, Glove, Count };
enum class Crate : uint8_t { Plants, Gear, Active };

struct Inventory {
    std::array<uint8_t, static_cast<size_t>(Gear::Count)> gearCopies{};
    std::array<uint8_t, static_cast<size_t>(Gear::Count)> gearStars{};
    std::array<bool, static_cast<size_t>(Active::Count)> activeOwned{};
    int equippedActive = -1;
    uint8_t equippedGearSlots = 3;
};

inline int StartSunCount(const Inventory& inv) {
    const auto n = std::min<int>(3, inv.gearCopies[static_cast<size_t>(Gear::StartPlus)]);
    return 50 + 25 * n;
}
inline bool AddGear(Inventory& inv, Gear item) {
    auto& count = inv.gearCopies[static_cast<size_t>(item)];
    if (count == 255) return false;
    ++count;
    inv.gearStars[static_cast<size_t>(item)] = static_cast<uint8_t>(std::min<int>(5, count / 5));
    return true;
}
inline bool AddActive(Inventory& inv, Active item) {
    auto& owned = inv.activeOwned[static_cast<size_t>(item)];
    if (owned) return false;
    owned = true;
    return true;
}
inline bool EquipActive(Inventory& inv, int item) {
    if (item < 0) { inv.equippedActive = -1; return true; }
    if (item >= static_cast<int>(Active::Count) || !inv.activeOwned[item]) return false;
    inv.equippedActive = item;
    return true;
}
template<class URNG>
inline int Roll(Crate crate, const Inventory& inv, URNG& rng) {
    if (crate == Crate::Gear) {
        std::uniform_int_distribution<int> d(0, static_cast<int>(Gear::Count)-1);
        return d(rng);
    }
    if (crate == Crate::Active) {
        std::array<int, static_cast<size_t>(Active::Count)> pool{};
        int n=0;
        for(int i=0;i<static_cast<int>(Active::Count);++i) if(!inv.activeOwned[i]) pool[n++]=i;
        if(!n) return -1;
        std::uniform_int_distribution<int> d(0,n-1);
        return pool[d(rng)];
    }
    return -1; // plant crate draws from the game's unlocked plant pool
}
inline int CratePrice(Crate c) {
    switch(c) { case Crate::Plants:return 1000; case Crate::Gear:return 5000; case Crate::Active:return 10000; }
    return 0;
}
} // namespace PvZCustom
