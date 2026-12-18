#pragma once
#include <algorithm>
#include <cstddef>
#include <random>
#include <vector>

namespace PvZCustom {

struct WaveEnemyOption {
    int enemyId = -1;
    int pointCost = 0;
    int maxPerWave = 0;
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

inline void AddSpawn(WavePlan& plan, int enemyId) {
    auto found = std::find_if(plan.spawns.begin(), plan.spawns.end(),
        [enemyId](const SpawnEntry& spawn) { return spawn.enemyId == enemyId; });
    if (found == plan.spawns.end()) {
        plan.spawns.push_back({enemyId, 1});
    } else {
        ++found->count;
    }
}

template <class RandomEngine>
inline WavePlan BuildWave(int round, int budget,
                          const std::vector<WaveEnemyOption>& options,
                          RandomEngine& random) {
    WavePlan plan;
    plan.roundNumber = std::max(1, std::min(25, round));
    plan.bossRound = plan.roundNumber == 25;
    plan.pointsRemaining = std::max(0, budget);

    std::vector<int> counts(options.size(), 0);
    while (plan.pointsRemaining > 0) {
        std::vector<std::size_t> eligible;
        for (std::size_t i = 0; i < options.size(); ++i) {
            const auto& option = options[i];
            if (!IsValidEnemyOption(option) || option.boss ||
                option.pointCost > plan.pointsRemaining ||
                (option.maxPerWave > 0 && counts[i] >= option.maxPerWave)) {
                continue;
            }
            eligible.push_back(i);
        }
        if (eligible.empty()) break;

        std::uniform_int_distribution<std::size_t> choose(0, eligible.size() - 1);
        const std::size_t selected = eligible[choose(random)];
        const auto& option = options[selected];
        AddSpawn(plan, option.enemyId);
        ++counts[selected];
        plan.pointsRemaining -= option.pointCost;
        plan.pointsSpent += option.pointCost;
    }

    // Bosses are not purchased with regular wave points. A valid boss is
    // inserted exactly once, and only on round 25.
    if (plan.bossRound) {
        std::vector<int> bossOptions;
        for (const auto& option : options) {
            if (option.boss && IsValidEnemyOption(option))
                bossOptions.push_back(option.enemyId);
        }
        if (!bossOptions.empty()) {
            std::uniform_int_distribution<std::size_t> choose(0, bossOptions.size() - 1);
            AddSpawn(plan, bossOptions[choose(random)]);
        }
    }

    return plan;
}

} // namespace PvZCustom
