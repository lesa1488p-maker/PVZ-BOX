#include "../pvz-src/Lawn/PlantCrate.h"
#include <cassert>
#include <random>
#include <vector>
int main() {
    using namespace PvZCustom;
    const std::vector<PlantReward> pool{{1, false}, {2, true}};
    assert(PlantRewardWeight(false) == 3);
    assert(PlantRewardWeight(true) == 1);
    std::mt19937 rng(42);
    int ordinary = 0, formerUpgrade = 0;
    for (int i = 0; i < 400000; ++i) {
        const int id = RollPlantReward(pool.begin(), pool.end(), rng);
        assert(id == 1 || id == 2);
        (id == 1 ? ordinary : formerUpgrade)++;
    }
    const double ratio = static_cast<double>(ordinary) / formerUpgrade;
    assert(ratio > 2.9 && ratio < 3.1);
}
