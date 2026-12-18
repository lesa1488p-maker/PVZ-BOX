#pragma once

#include "CustomItems.h"
#include <algorithm>
#include <vector>

namespace PvZCustom {

struct PlayerLoadout {
    std::vector<int> plants;
    int activeItem = -1; // -1 means shovel; otherwise this item replaces it.
};

enum class LoadoutError : std::uint8_t {
    None, NoPlants, TooManyPlants, PlantNotOwned, DuplicatePlant,
    ActiveItemNotOwned, InvalidGearSlot, GearNotOwned, DuplicateGear
};

inline LoadoutError ValidatePlantSelection(const Inventory& inventory,
                                           const std::vector<int>& plants,
                                           const std::vector<int>& ownedPlants) {
    if (plants.empty()) return LoadoutError::NoPlants;
    if (plants.size() > static_cast<std::size_t>(SeedSlotCount(inventory)))
        return LoadoutError::TooManyPlants;
    for (std::size_t i = 0; i < plants.size(); ++i) {
        if (plants[i] < 0 ||
            std::find(ownedPlants.begin(), ownedPlants.end(), plants[i]) == ownedPlants.end())
            return LoadoutError::PlantNotOwned;
        for (std::size_t j = 0; j < i; ++j)
            if (plants[i] == plants[j]) return LoadoutError::DuplicatePlant;
    }
    return LoadoutError::None;
}

inline LoadoutError ValidateLoadout(const ShopState& profile, const PlayerLoadout& loadout) {
    const auto plantError = ValidatePlantSelection(profile.items, loadout.plants, profile.ownedPlants);
    if (plantError != LoadoutError::None) return plantError;

    if (loadout.activeItem < -1 ||
        loadout.activeItem >= static_cast<int>(Active::Count))
        return LoadoutError::ActiveItemNotOwned;
    if (loadout.activeItem >= 0 &&
        !profile.items.activeOwned[static_cast<std::size_t>(loadout.activeItem)])
        return LoadoutError::ActiveItemNotOwned;

    for (std::size_t i = 0; i < profile.items.equippedGears.size(); ++i) {
        const int gear = profile.items.equippedGears[i];
        if (gear < -1 || gear >= static_cast<int>(Gear::Count))
            return LoadoutError::InvalidGearSlot;
        if (i >= static_cast<std::size_t>(GearSlotCount(profile.items)) && gear != -1)
            return LoadoutError::InvalidGearSlot;
        if (gear >= 0 && profile.items.gearCopies[static_cast<std::size_t>(gear)] == 0)
            return LoadoutError::GearNotOwned;
        for (std::size_t j = 0; j < i; ++j)
            if (gear >= 0 && profile.items.equippedGears[j] == gear)
                return LoadoutError::DuplicateGear;
    }
    return LoadoutError::None;
}

inline bool UsesShovel(const PlayerLoadout& loadout) {
    return loadout.activeItem < 0;
}

} // namespace PvZCustom
