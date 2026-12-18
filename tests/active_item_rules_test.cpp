#include "ActiveItemRules.h"
#include <cassert>
#include <cmath>
using namespace PvZCustom;
int main() {
    assert(std::fabs(ActiveItemRules::EffectDuration(Active::Oil) - 10.0f) < 0.001f);
    assert(std::fabs(ActiveItemRules::EffectDuration(Active::IceShroom) - 15.0f) < 0.001f);
    assert(ActiveItemRules::HammerHits() == 3);
    assert(ActiveItemRules::Target(Active::Oil) == ActiveTarget::Zombie);
    assert(ActiveItemRules::Target(Active::BowlingNut) == ActiveTarget::Cell);
    assert(ActiveItemRules::Target(Active::Glove) == ActiveTarget::PlantThenCell);
    assert(std::fabs(ActiveItemRules::Cooldown(Active::Glove) - 10.0f) < 0.001f);
}
