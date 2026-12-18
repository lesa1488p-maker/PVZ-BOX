#pragma once

#include "CustomItems.h"
#include <array>
#include <cstddef>
#include <cstdint>

namespace PvZCustom {

enum class ActiveTarget : uint8_t { None, Zombie, Cell, PlantThenCell };
enum class ActiveUseState : uint8_t { Idle, AwaitingTarget, AwaitingDestination };
enum class ActiveUseResult : uint8_t {
    Accepted, NotEquipped, CoolingDown, WrongTarget, AlreadyAwaitingTarget
};

// Engine-independent runtime contract. Board/input code must call CompleteUse
// only after the actual game effect has been created successfully.
class ActiveItemRuntime {
public:
    ActiveItemRuntime() = default;

    bool Equip(int activeIndex) {
        if (activeIndex < -1 || activeIndex >= static_cast<int>(Active::Count)) return false;
        mEquipped = activeIndex;
        CancelTargeting();
        return true;
    }

    int Equipped() const { return mEquipped; }
    ActiveUseState State() const { return mState; }
    float CooldownRemaining() const {
        return mEquipped < 0 ? 0.0f : mCooldowns[static_cast<std::size_t>(mEquipped)];
    }

    void Update(float elapsedSeconds) {
        if (elapsedSeconds <= 0.0f) return;
        for (float& cooldown : mCooldowns) {
            cooldown -= elapsedSeconds;
            if (cooldown < 0.0f) cooldown = 0.0f;
        }
    }

    ActiveUseResult BeginUse(ActiveTarget target) {
        if (mEquipped < 0) return ActiveUseResult::NotEquipped;
        if (mState != ActiveUseState::Idle) return ActiveUseResult::AlreadyAwaitingTarget;
        if (CooldownRemaining() > 0.0f) return ActiveUseResult::CoolingDown;
        if (target != RequiredTarget(static_cast<Active>(mEquipped))) return ActiveUseResult::WrongTarget;
        mState = ActiveUseState::AwaitingTarget;
        return ActiveUseResult::Accepted;
    }

    bool SelectPlantForTransfer() {
        if (mEquipped != static_cast<int>(Active::Glove) || mState != ActiveUseState::AwaitingTarget)
            return false;
        mState = ActiveUseState::AwaitingDestination;
        return true;
    }

    // Called only after a valid target and successful effect creation.
    // Glove cannot complete until both source plant and destination are chosen.
    bool CompleteUse() {
        if (mEquipped < 0 || mState == ActiveUseState::Idle) return false;
        if (mEquipped == static_cast<int>(Active::Glove) &&
            mState != ActiveUseState::AwaitingDestination) return false;
        if (mEquipped != static_cast<int>(Active::Glove) &&
            mState != ActiveUseState::AwaitingTarget) return false;
        mCooldowns[static_cast<std::size_t>(mEquipped)] = CooldownFor(static_cast<Active>(mEquipped));
        CancelTargeting();
        return true;
    }

    void CancelTargeting() { mState = ActiveUseState::Idle; }

    static float CooldownFor(Active item) {
        switch (item) {
            case Active::Oil: return 7.5f;
            case Active::IceShroom: return 100.0f;
            case Active::BowlingNut: return 30.0f;
            case Active::Hammer: return 45.0f;
            case Active::Glove: return 10.0f;
            default: return 0.0f;
        }
    }

    static ActiveTarget RequiredTarget(Active item) {
        switch (item) {
            case Active::Oil: return ActiveTarget::Zombie;
            case Active::IceShroom: return ActiveTarget::None;
            case Active::BowlingNut:
            case Active::Hammer: return ActiveTarget::Cell;
            case Active::Glove: return ActiveTarget::PlantThenCell;
            default: return ActiveTarget::None;
        }
    }

private:
    int mEquipped = -1;
    ActiveUseState mState = ActiveUseState::Idle;
    std::array<float, static_cast<std::size_t>(Active::Count)> mCooldowns{};
};

} // namespace PvZCustom
