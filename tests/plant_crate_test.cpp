#include "../pvz-src/Lawn/PlantCrate.h"
#include <cassert>
#include <cmath>
#include <random>
#include <vector>

int main() {
    using namespace PvZCustom;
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
}
