#pragma once

#include "ActiveItemRuntime.h"

namespace PvZCustom {

struct ActiveItemRules {
    static float EffectDuration(Active item) {
        switch (item) {
            case Active::Oil: return 10.0f;
            case Active::IceShroom: return 15.0f;
            default: return 0.0f;
        }
    }

    static int HammerHits() { return 3; }
    static float Cooldown(Active item) { return ActiveItemRuntime::CooldownFor(item); }
    static ActiveTarget Target(Active item) { return ActiveItemRuntime::RequiredTarget(item); }
};

} // namespace PvZCustom
