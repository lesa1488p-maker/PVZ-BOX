#pragma once

#include "RoguelikeSession.h"
#include "WaveDirector.h"
#include "PlayerLoadout.h"
#include <random>
#include <limits>
#include <vector>

namespace PvZCustom {

enum class RunState : std::uint8_t { NotStarted, Preparing, InRound, RoundComplete, Finished };

class RoguelikeRun {
public:
    bool Start(const ShopState& profile, BoardLocation location,
               const std::vector<int>& selectedPlants, std::uint32_t seed) {
        if (mState != RunState::NotStarted && mState != RunState::Finished) return false;
        if (selectedPlants.empty() || selectedPlants.size() > static_cast<std::size_t>(GearEffects::SeedSlots(profile.items))) return false;
        for (std::size_t i = 0; i < selectedPlants.size(); ++i) {
            if (selectedPlants[i] < 0 || !OwnsPlant(profile, selectedPlants[i])) return false;
            for (std::size_t j = 0; j < i; ++j)
                if (selectedPlants[i] == selectedPlants[j]) return false;
        }

        mInventory = profile.items;
        mLocation = location;
        mSelectedPlants = selectedPlants;
        mRng.seed(seed);
        mModifiers = RollSessionModifiers(mInventory, mRng);
        mRound = 1;
        mCurrentWave = WavePlan{};
        mState = RunState::Preparing;
        return true;
    }

    bool Start(const ShopState& profile, BoardLocation location,
               const PlayerLoadout& loadout, std::uint32_t seed) {
        if (ValidateLoadout(profile, loadout) != LoadoutError::None) return false;
        ShopState configured = profile;
        configured.items.equippedActive = loadout.activeItem;
        return Start(configured, location, loadout.plants, seed);
    }

    bool StartRandomLocation(const ShopState& profile,
                             const PlayerLoadout& loadout, std::uint32_t seed) {
        std::mt19937 locationRng(seed);
        const BoardLocation location = RollBoardLocation(locationRng);
        return Start(profile, location, loadout, locationRng());
    }

    bool PrepareRound(int pointBudget, const std::vector<WaveEnemyOption>& enemies) {
        if (mState != RunState::Preparing || pointBudget <= 0) return false;
        mCurrentWave = BuildWave(mRound, pointBudget, enemies, mRng);
        if (mCurrentWave.spawns.empty()) return false;
        mState = RunState::InRound;
        return true;
    }

    bool CompleteRound(ShopState& profile, bool bossDefeated = false) {
        if (mState != RunState::InRound) return false;
        if (IsBossRound() && !bossDefeated) return false;
        const int reward = static_cast<int>(RoundRewardBeforeRounding(mInventory));
        if (reward < 0 || profile.coins > std::numeric_limits<int>::max() - reward) return false;
        profile.coins += reward;
        mState = RunState::RoundComplete;
        return true;
    }

    bool Advance() {
        if (mState != RunState::RoundComplete) return false;
        if (mRound >= SessionRoundCount) {
            mState = RunState::Finished;
            return true;
        }
        ++mRound;
        mCurrentWave = WavePlan{};
        mState = RunState::Preparing;
        return true;
    }

    RunState State() const { return mState; }
    int Round() const { return mRound; }
    BoardLocation Location() const { return mLocation; }
    BoardLocation Location() const { return mLocation; }
    const SessionModifiers& Modifiers() const { return mModifiers; }
    const WavePlan& CurrentWave() const { return mCurrentWave; }
    const std::vector<int>& SelectedPlants() const { return mSelectedPlants; }
    bool IsBossRound() const { return PvZCustom::IsBossRound(mRound); }
    int EquippedActive() const { return mInventory.equippedActive; }
    bool UsesShovel() const { return mInventory.equippedActive < 0; }
    int StartSun() const { return GearEffects::StartSun(mInventory); }
    int ExtraSupportRows() const { return GearEffects::ExtraSupportRows(mInventory, mLocation); }

private:
    RunState mState = RunState::NotStarted;
    int mRound = 0;
    BoardLocation mLocation = BoardLocation::Lawn;
    Inventory mInventory{};
    SessionModifiers mModifiers{};
    WavePlan mCurrentWave{};
    std::vector<int> mSelectedPlants;
    std::mt19937 mRng{0};
};

} // namespace PvZCustom
