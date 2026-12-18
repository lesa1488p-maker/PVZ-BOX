#include "CrateShop.h"
#include <cassert>
#include <random>
using namespace PvZCustom;

int main() {
    std::mt19937 rng(99);
    ShopState state;
    state.coins = 999;
    const std::vector<PlantReward> plants{{1},{2},{3}};
    auto result = PurchaseCrate(state, Crate::Plants, plants, rng);
    assert(result.status == PurchaseStatus::InsufficientFunds);
    assert(state.coins == 999);
    assert(state.ownedPlants.empty());

    state.coins = 1000;
    result = PurchaseCrate(state, Crate::Plants, plants, rng);
    assert(result.status == PurchaseStatus::Purchased);
    assert(state.coins == 0);
    assert(result.rewardId >= 1 && result.rewardId <= 3);
    assert(OwnsPlant(state, result.rewardId));

    state.coins = 10000;
    const int previous = static_cast<int>(state.ownedPlants.size());
    result = PurchaseCrate(state, Crate::Plants, plants, rng);
    assert(result.status == PurchaseStatus::Purchased);
    assert(state.ownedPlants.size() == static_cast<std::size_t>(previous + 1));
    assert(OwnsPlant(state, result.rewardId));

    // The last catalog plant can still be unlocked.
    state.coins = 10000;
    result = PurchaseCrate(state, Crate::Plants, plants, rng);
    assert(result.status == PurchaseStatus::Purchased);
    assert(state.ownedPlants.size() == 3);

    // All catalog plants are owned: no charge and no fake reward.
    state.coins = 10000;
    result = PurchaseCrate(state, Crate::Plants, plants, rng);
    assert(result.status == PurchaseStatus::NoRewardAvailable);
    assert(state.coins == 10000);

    state.coins = 5000;
    result = PurchaseCrate(state, Crate::Gear, plants, rng);
    assert(result.status == PurchaseStatus::Purchased);
    assert(state.coins == 0);
    assert(result.rewardId >= 0);
    assert(state.items.gearCopies[static_cast<std::size_t>(result.rewardId)] == 1);

    state.coins = 10000;
    result = PurchaseCrate(state, Crate::Active, plants, rng);
    assert(result.status == PurchaseStatus::Purchased);
    assert(state.coins == 0);
    assert(state.items.activeOwned[static_cast<std::size_t>(result.rewardId)]);

    state.coins = 10000;
    for (int i = 0; i < static_cast<int>(Active::Count); ++i)
        state.items.activeOwned[static_cast<std::size_t>(i)] = true;
    result = PurchaseCrate(state, Crate::Active, plants, rng);
    assert(result.status == PurchaseStatus::NoRewardAvailable);
    assert(state.coins == 10000);
}
