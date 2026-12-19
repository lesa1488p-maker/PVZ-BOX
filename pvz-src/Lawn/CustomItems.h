#pragma once
#include <array>
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <random>

namespace PvZCustom {

enum class Gear : uint8_t {
    DeskLamp, SunPlus, GigaSun, ExtraSeedSlot, Chocolate,
    BigMoney, StartPlus, EnergyDrink, ExtraGearSlot, Count
};
enum class Active : uint8_t { Oil, IceShroom, BowlingNut, Hammer, Glove, Count };
enum class Crate : uint8_t { Plants, Gear, Active };

struct Inventory {
    std::array<uint8_t, static_cast<std::size_t>(Gear::Count)> gearCopies{};
    std::array<uint8_t, static_cast<std::size_t>(Gear::Count)> gearStars{};
    std::array<bool, static_cast<std::size_t>(Active::Count)> activeOwned{};
    int equippedActive = -1;
    std::array<int, 3> equippedGears{{-1, -1, -1}};
};

inline bool IsGearEquipped(const Inventory& inv, Gear item) {
    for (int equipped : inv.equippedGears)
        if (equipped == static_cast<int>(item)) return true;
    return false;
}

inline int MaxGearCopies(Gear item) {
    switch (item) {
        case Gear::DeskLamp:
        case Gear::SunPlus:
        case Gear::GigaSun:
        case Gear::BigMoney:
        case Gear::EnergyDrink: return 1;
        case Gear::ExtraSeedSlot: return 4; // 6 base slots -> 10 maximum
        case Gear::Chocolate: return 2;
        case Gear::StartPlus: return 3;
        case Gear::ExtraGearSlot: return 2; // 1 base slot -> 3 maximum
        default: return 0;
    }
}

inline int StartSunCount(const Inventory& inv) {
    return 50 + (IsGearEquipped(inv, Gear::SunPlus) &&
                 inv.gearCopies[static_cast<std::size_t>(Gear::SunPlus)] > 0 ? 25 : 0);
}

// START PLUS creates three additional support rows at session start.
// Pool: lily pads. Roof: flower pots. The ordinary lawn gets no extra rows.
enum class BoardLocation : uint8_t { Lawn, Pool, Roof };
inline int StartPlusExtraRows(const Inventory& inv, BoardLocation location) {
    if (inv.gearCopies[static_cast<std::size_t>(Gear::StartPlus)] == 0 ||
        !IsGearEquipped(inv, Gear::StartPlus)) return 0;
    return (location == BoardLocation::Pool || location == BoardLocation::Roof) ? 3 : 0;
}

inline int SeedSlotCount(const Inventory& inv) {
    return 6 + std::min<int>(4, inv.gearCopies[static_cast<std::size_t>(Gear::ExtraSeedSlot)]);
}
inline int GearSlotCount(const Inventory& inv) {
    return 1 + std::min<int>(2, inv.gearCopies[static_cast<size_t>(Gear::ExtraGearSlot)]);
}
inline bool Owns(const Inventory& inv, Active item) {
    const auto i = static_cast<std::size_t>(item);
    return i < inv.activeOwned.size() && inv.activeOwned[i];
}
inline bool AddGear(Inventory& inv, Gear item) {
    const auto i = static_cast<std::size_t>(item);
    if (i >= inv.gearCopies.size()) return false;
    auto& count = inv.gearCopies[i];
    if (count >= MaxGearCopies(item)) return false;
    ++count;
    inv.gearStars[i] = count;
    return true;
}

inline int GearStarCount(const Inventory& inv, Gear item) {
    const auto i = static_cast<std::size_t>(item);
    return i < inv.gearStars.size() ? inv.gearStars[i] : 0;
}
inline bool AddActive(Inventory& inv, Active item) {
    const auto i = static_cast<std::size_t>(item);
    if (i >= inv.activeOwned.size()) return false;
    auto& owned = inv.activeOwned[i];
    if (owned) return false;
    owned = true;
    return true;
}
inline bool EquipActive(Inventory& inv, int item) {
    if (item < 0) { inv.equippedActive = -1; return true; }
    if (item >= static_cast<int>(Active::Count) || !inv.activeOwned[static_cast<std::size_t>(item)]) return false;
    inv.equippedActive = item;
    return true;
}
inline bool EquipGear(Inventory& inv, int slot, int item) {
    if (slot < 0 || slot >= GearSlotCount(inv) || slot >= static_cast<int>(inv.equippedGears.size())) return false;
    if (item < 0) { inv.equippedGears[slot] = -1; return true; }
    if (item >= static_cast<int>(Gear::Count) || inv.gearCopies[static_cast<std::size_t>(item)] == 0) return false;
    for (int i = 0; i < GearSlotCount(inv); ++i)
        if (i != slot && inv.equippedGears[static_cast<std::size_t>(i)] == item) return false;
    inv.equippedGears[slot] = item;
    return true;
}

// Each plant in the unlocked plant catalog has the same probability.
// Former upgrades are ordinary standalone plants; no separate weighting.
struct PlantReward { int plantId; };

template<class It, class URNG>
inline int RollPlant(It first, It last, URNG& rng) {
    const auto count = static_cast<int>(last - first);
    if (count <= 0) return -1;
    std::uniform_int_distribution<int> pick(0, count - 1);
    return (first + pick(rng))->plantId;
}

inline constexpr std::array<Crate, 3> VisibleStoreCrates{
    Crate::Plants, Crate::Gear, Crate::Active
};

template<class URNG>
inline int Roll(Crate crate, const Inventory& inv, URNG& rng) {
    if (crate == Crate::Gear) {
        std::array<int, static_cast<size_t>(Gear::Count)> available{};
        int count = 0;
        for (int i = 0; i < static_cast<int>(Gear::Count); ++i)
            if (inv.gearCopies[static_cast<std::size_t>(i)] < MaxGearCopies(static_cast<Gear>(i))) available[count++] = i;
        if (!count) return -1;
        std::uniform_int_distribution<int> d(0, count - 1);
        return available[d(rng)];
    }
    if (crate == Crate::Active) {
        std::array<int, static_cast<size_t>(Active::Count)> available{};
        int count = 0;
        for (int i = 0; i < static_cast<int>(Active::Count); ++i)
            if (!inv.activeOwned[static_cast<std::size_t>(i)]) available[count++] = i;
        if (!count) return -1;
        std::uniform_int_distribution<int> d(0, count - 1);
        return available[d(rng)];
    }
    return -1; // Plant crate uses RollPlant with the actual unlocked catalog.
}

inline int CratePrice(Crate c) {
    switch (c) {
        case Crate::Plants: return 1000;
        case Crate::Gear: return 5000;
        case Crate::Active: return 10000;
    }
    return 0;
}

} // namespace PvZCustom
