#pragma once

#include "CustomItems.h"
#include <algorithm>
#include <random>
#include <vector>

namespace PvZCustom {

struct ShopState {
    Inventory items;
    int coins = 0;
    std::vector<int> ownedPlants;
};

enum class PurchaseStatus : uint8_t {
    Purchased, InsufficientFunds, NoRewardAvailable, InvalidPlantCatalog
};

struct PurchaseResult {
    PurchaseStatus status = PurchaseStatus::NoRewardAvailable;
    Crate crate = Crate::Plants;
    int rewardId = -1;
    int price = 0;
};

inline bool OwnsPlant(const ShopState& state, int plantId) {
    return std::find(state.ownedPlants.begin(), state.ownedPlants.end(), plantId)
        != state.ownedPlants.end();
}

// A purchase is charged only after a valid reward has been selected and applied.
// Plant crates unlock a plant not already owned; the catalog is supplied by the game.
template<class URNG>
inline PurchaseResult PurchaseCrate(ShopState& state,
                                    Crate crate,
                                    const std::vector<PlantReward>& plantCatalog,
                                    URNG& rng) {
    PurchaseResult result;
    result.crate = crate;
    result.price = CratePrice(crate);

    if (crate == Crate::Plants) {
        if (plantCatalog.empty()) {
            result.status = PurchaseStatus::InvalidPlantCatalog;
            return result;
        }
        std::vector<int> available;
        available.reserve(plantCatalog.size());
        for (const auto& plant : plantCatalog) {
            if (plant.plantId < 0) continue;
            if (!OwnsPlant(state, plant.plantId) &&
                std::find(available.begin(), available.end(), plant.plantId) == available.end())
                available.push_back(plant.plantId);
        }
        if (available.empty()) {
            result.status = PurchaseStatus::NoRewardAvailable;
            return result;
        }
        if (state.coins < result.price) {
            result.status = PurchaseStatus::InsufficientFunds;
            return result;
        }
        std::uniform_int_distribution<std::size_t> pick(0, available.size() - 1);
        result.rewardId = available[pick(rng)];
        state.ownedPlants.push_back(result.rewardId);
    } else {
        if (crate != Crate::Gear && crate != Crate::Active) {
            result.status = PurchaseStatus::NoRewardAvailable;
            return result;
        }
        if (state.coins < result.price) {
            result.status = PurchaseStatus::InsufficientFunds;
            return result;
        }
        result.rewardId = Roll(crate, state.items, rng);
        if (result.rewardId < 0) {
            result.status = PurchaseStatus::NoRewardAvailable;
            return result;
        }
        const bool applied = crate == Crate::Gear
            ? AddGear(state.items, static_cast<Gear>(result.rewardId))
            : AddActive(state.items, static_cast<Active>(result.rewardId));
        if (!applied) {
            result.rewardId = -1;
            result.status = PurchaseStatus::NoRewardAvailable;
            return result;
        }
    }

    state.coins -= result.price;
    result.status = PurchaseStatus::Purchased;
    return result;
}

} // namespace PvZCustom
