#include "ActiveItemRuntime.h"
#include <cassert>
#include <cmath>
using namespace PvZCustom;

int main() {
    ActiveItemRuntime runtime;
    assert(runtime.BeginUse(ActiveTarget::Zombie) == ActiveUseResult::NotEquipped);
    assert(runtime.Equip(static_cast<int>(Active::Oil)));
    assert(runtime.BeginUse(ActiveTarget::Cell) == ActiveUseResult::WrongTarget);
    assert(runtime.BeginUse(ActiveTarget::Zombie) == ActiveUseResult::Accepted);
    assert(runtime.CompleteUse());
    assert(std::fabs(runtime.CooldownRemaining() - 7.5f) < 0.001f);
    assert(runtime.BeginUse(ActiveTarget::Zombie) == ActiveUseResult::CoolingDown);
    runtime.Update(7.5f);
    assert(runtime.CooldownRemaining() == 0.0f);
    assert(runtime.BeginUse(ActiveTarget::Zombie) == ActiveUseResult::Accepted);
    runtime.CancelTargeting();
    assert(runtime.CooldownRemaining() == 0.0f);

    assert(runtime.Equip(static_cast<int>(Active::Glove)));
    assert(runtime.BeginUse(ActiveTarget::PlantThenCell) == ActiveUseResult::Accepted);
    assert(!runtime.CompleteUse()); // no destination: no successful transfer
    assert(runtime.CooldownRemaining() == 0.0f);
    assert(runtime.SelectPlantForTransfer());
    assert(runtime.State() == ActiveUseState::AwaitingDestination);
    assert(runtime.CompleteUse());
    assert(std::fabs(runtime.CooldownRemaining() - 10.0f) < 0.001f);

    assert(runtime.Equip(static_cast<int>(Active::IceShroom)));
    assert(runtime.BeginUse(ActiveTarget::Zombie) == ActiveUseResult::WrongTarget);
    assert(runtime.BeginUse(ActiveTarget::None) == ActiveUseResult::Accepted);
    assert(runtime.CompleteUse());
    assert(std::fabs(runtime.CooldownRemaining() - 100.0f) < 0.001f);
    assert(runtime.Equip(-1));
    assert(runtime.BeginUse(ActiveTarget::None) == ActiveUseResult::NotEquipped);
}
