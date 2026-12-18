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
    std::array<uint8_t, static_cast<size_t>(Gear::Count)> gearCopies{};
    std::array<uint8_t, static_cast<size_t>(Gear::Count)> gearStars{};
    std::array<bool, static_cast<size_t>(Active::Count)> activeOwned{};
    int equippedActive = -1;
};

inline int StartSunCount(const Inventory& inv) {
    const auto n = std::min<int>(3, inv.gearCopies[static_cast<size_t>(Gear::StartPlus)]);
    return 50 + 25 * n;
}
inline bool Owns(const Inventory& inv, Active item) {
    return inv.activeOwned[static_cast<size_t>(item)];
}
inline bool AddGear(Inventory& inv, Gear item) {
    auto& count = inv.gearCopies[static_cast<size_t>(item)];
    if (item == Gear::StartPlus && count >= 3) return false;
    if (count == 255) return false;
    ++count;
    // Star thresholds and effects are gear-specific; the game rules set them.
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

// Former plant upgrades become ordinary plant rewards in this mod.
// Integer weights: normal plant = 3, former upgrade = 1 (exactly 3x rarer).
struct PlantReward {
    int plantId;
    bool formerUpgrade;
};

inline constexpr int PlantWeight(const PlantReward& plant) {
    return plant.formerUpgrade ? 1 : 3;
}

template<class It, class URNG>
inline int RollPlant(It first, It last, URNG& rng) {
    int totalWeight = 0;
    for (auto it = first; it != last; ++it) totalWeight += PlantWeight(*it);
    if (totalWeight <= 0) return -1;

    std::uniform_int_distribution<int> pick(1, totalWeight);
    int ticket = pick(rng);
    for (auto it = first; it != last; ++it) {
        ticket -= PlantWeight(*it);
        if (ticket <= 0) return it->plantId;
    }
    return -1;
}

// Crazy Dave's shop contains exactly these three crates, in this order.
inline constexpr std::array<Crate, 3> VisibleStoreCrates{
    Crate::Plants, Crate::Gear, Crate::Active
};

template<class URNG>
inline int Roll(Crate crate, const Inventory& inv, URNG& rng) {
    if (crate == Crate::Gear) {
        std::uniform_int_distribution<int> d(0, static_cast<int>(Gear::Count) - 1);
        return d(rng); // duplicates intentionally allowed
    }
    if (crate == Crate::Active) {
        std::array<int, static_cast<size_t>(Active::Count)> available{};
        int count = 0;
        for (int i = 0; i < static_cast<int>(Active::Count); ++i)
            if (!inv.activeOwned[i]) available[count++] = i;
        if (!count) return -1;
        std::uniform_int_distribution<int> d(0, count - 1);
        return available[d(rng)];
    }
    return -1; // Plant rewards use RollPlant with the actual plant catalog.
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
