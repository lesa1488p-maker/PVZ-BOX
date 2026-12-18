#include "WaveDirector.h"
#include <cassert>
#include <numeric>
#include <random>
#include <vector>
using namespace PvZCustom;

int main() {
    const std::vector<WaveEnemyOption> pool{
        {10, 1, 0, false},
        {11, 3, 2, false},
        {12, 7, 1, false},
        {99, 1, 0, true}
    };
    std::mt19937 rng(20261218);

    const auto wave = BuildWave(8, 20, pool, rng);
    assert(wave.roundNumber == 8);
    assert(!wave.bossRound);
    assert(wave.pointsSpent <= 20);
    assert(wave.pointsRemaining == 20 - wave.pointsSpent);

    int total = 0;
    for (const auto& spawn : wave.spawns) {
        assert(spawn.enemyId != 99);
        assert(spawn.count > 0);
        total += spawn.count;
        if (spawn.enemyId == 11) assert(spawn.count <= 2);
        if (spawn.enemyId == 12) assert(spawn.count <= 1);
    }
    assert(total > 0);

    const std::vector<WaveEnemyOption> expensive{{1, 100, 0, false}};
    const auto empty = BuildWave(2, 10, expensive, rng);
    assert(empty.spawns.empty());
    assert(empty.pointsSpent == 0);
    assert(empty.pointsRemaining == 10);

    const auto boss = BuildWave(25, 10, pool, rng);
    assert(boss.bossRound);
    assert(boss.roundNumber == 25);

    const auto clampedLow = BuildWave(0, 0, pool, rng);
    assert(clampedLow.roundNumber == 1);
    const auto clampedHigh = BuildWave(100, 0, pool, rng);
    assert(clampedHigh.roundNumber == 25);
}
