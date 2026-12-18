#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <random>
#include <vector>

namespace PvZCustom {

struct WaveEnemyOption {
    int enemyId = -1;
    int pointCost = 0;
    int maxPerWave = 0; // 0 means unlimited
    bool boss = false;
};

struct SpawnEntry {
    int enemyId = -1;
    int count = 0;
};

struct WavePlan {
    int roundNumber = 0;
    int pointsSpent = 0;
    int pointsRemaining = 0;
    bool bossRound = false;
    std::vector<SpawnEntry> spawns;
};

inline bool IsValidEnemyOption(const WaveEnemyOption& option) {
    return option.enemyId >= 0 && option.pointCost > 0;
}

// The caller supplies the round's point budget and the unlocked enemy pool.
// The director spends points on random affordable enemies. It does not invent
// enemy costs or IDs and does not spawn anything into the engine.
template<class URNG>
inline WavePlan BuildWave(int roundNumber,
                          int pointBudget,
                          const std::vector<WaveEnemyOption>& options,
                          URNG& rng) {
    WavePlan result;
    result.roundNumber = std::max(1, std::min(25, roundNumber));
    result.bossRound = result.roundNumber == 25;
    result.pointsRemaining = std::max(0, pointBudget);

    std::vector<int> counts(options.size(), 0);
    while (result.pointsRemaining > 0) {
        std::vector<std::size_t> eligible;
        eligible.reserve(options.size());

        for (std::size_t i = 0; i < options.size(); ++i) {
            const auto& option = options[i];
            if (!IsValidEnemyOption(option) || option.boss) continue;
            if (option.pointCost > result.pointsRemaining) continue;
            if (option.maxPerWave > 0 && counts[i] >= option.maxPerWave) continue;
            eligible.push_back(i);
        }

        if (eligible.empty()) break;
        std::uniform_int_distribution<std::size_t> pick(0, eligible.size() - 1);
        const std::size_t selected = eligible[pick(rng)];
        const auto& option = options[selected];

        auto found = std::find_if(result.spawns.begin(), result.spawns.end(),
            [&](const SpawnEntry& entry) { return entry.enemyId == option.enemyId; });
        if (found == result.spawns.end()) result.spawns.push_back({option.enemyId, 1});
        else ++found->count;

        ++counts[selected];
        result.pointsRemaining -= option.pointCost;
        result.pointsSpent += option.pointCost;
    }

    return result;
}

} // namespace PvZCustom
