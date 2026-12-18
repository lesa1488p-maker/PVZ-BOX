#include "WaveDirector.h"
#include <cassert>
#include <random>
#include <vector>
using namespace PvZCustom;

static int CountFor(const WavePlan& plan, int id) {
    for (const auto& spawn : plan.spawns)
        if (spawn.enemyId == id) return spawn.count;
    return 0;
}

int main() {
    const std::vector<WaveEnemyOption> options{
        {10, 1, 0, false}, {11, 3, 2, false}, {12, 7, 1, false},
        {99, 1, 0, true}, {100, 2, 0, true}
    };
    std::mt19937 random(1);

    const auto regular = BuildWave(8, 20, options, random);
    assert(regular.roundNumber == 8 && !regular.bossRound);
    assert(regular.pointsSpent <= 20);
    assert(regular.pointsRemaining == 20 - regular.pointsSpent);
    assert(CountFor(regular, 99) == 0 && CountFor(regular, 100) == 0);
    assert(CountFor(regular, 11) <= 2 && CountFor(regular, 12) <= 1);
    int regularTotal = 0;
    for (const auto& spawn : regular.spawns) regularTotal += spawn.count;
    assert(regularTotal > 0);

    const auto boss = BuildWave(25, 10, options, random);
    assert(boss.bossRound && boss.roundNumber == 25);
    assert((CountFor(boss, 99) == 1) != (CountFor(boss, 100) == 1));
    assert(CountFor(boss, 99) + CountFor(boss, 100) == 1);
    assert(boss.pointsSpent <= 10);

    const auto clampedLow = BuildWave(0, 0, options, random);
    assert(clampedLow.roundNumber == 1 && !clampedLow.bossRound);
    assert(clampedLow.spawns.empty());

    const auto clampedHigh = BuildWave(99, 0, options, random);
    assert(clampedHigh.roundNumber == 25 && clampedHigh.bossRound);
    assert(CountFor(clampedHigh, 99) + CountFor(clampedHigh, 100) == 1);
}
