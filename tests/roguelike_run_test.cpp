#include "RoguelikeRun.h"
#include <cassert>
#include <vector>
using namespace PvZCustom;

int main() {
    ShopState profile;
    profile.coins = 0;
    profile.ownedPlants = {1,2,3,4,5,6,7};
    assert(AddGear(profile.items, Gear::SunPlus));
    assert(AddGear(profile.items, Gear::BigMoney));
    assert(AddGear(profile.items, Gear::StartPlus));
    assert(AddActive(profile.items, Active::Oil));
    assert(AddGear(profile.items, Gear::ExtraSeedSlot));
    assert(AddGear(profile.items, Gear::ExtraGearSlot));
    assert(AddGear(profile.items, Gear::ExtraGearSlot));
    assert(EquipGear(profile.items, 0, static_cast<int>(Gear::SunPlus)));
    assert(EquipGear(profile.items, 1, static_cast<int>(Gear::BigMoney)));
    assert(EquipGear(profile.items, 2, static_cast<int>(Gear::StartPlus)));

    RoguelikeRun run;
    assert(!run.PrepareRound(10, {}));
    PlayerLoadout loadout;
    loadout.plants = {1,2,3,4,5,6,7};
    loadout.activeItem = static_cast<int>(Active::Oil);
    assert(run.Start(profile, BoardLocation::Pool, loadout, 123));
    assert(run.EquippedActive() == static_cast<int>(Active::Oil));
    assert(!run.UsesShovel());
    assert(run.State() == RunState::Preparing);
    assert(run.Round() == 1);
    assert(run.StartSun() == 75);
    assert(run.ExtraSupportRows() == 3);
    assert(!run.CompleteRound(profile));

    const std::vector<WaveEnemyOption> enemies{{10,1,0,false},{11,3,2,false},{99,1,0,true}};
    for (int round = 1; round <= 25; ++round) {
        assert(run.Round() == round);
        assert(run.IsBossRound() == (round == 25));
        assert(!run.PrepareRound(0, enemies));
        assert(!run.PrepareRound(20, {}));
        assert(run.PrepareRound(20, enemies));
        assert(run.State() == RunState::InRound);
        assert(!run.PrepareRound(20, enemies));
        const int before = profile.coins;
        if (round == 25) assert(!run.CompleteRound(profile));
        assert(run.CompleteRound(profile, round == 25));
        assert(profile.coins == before + 750);
        assert(!run.CompleteRound(profile));
        if (round < 25) {
            assert(run.Advance());
            assert(run.State() == RunState::Preparing);
        }
    }
    assert(run.Advance());
    assert(run.State() == RunState::Finished);
    assert(profile.coins == 25 * 750);
    assert(!run.Advance());
    assert(run.StartRandomLocation(profile, loadout, 9876));
    assert(run.Location() == BoardLocation::Lawn ||
           run.Location() == BoardLocation::Pool ||
           run.Location() == BoardLocation::Roof);
    assert(run.State() == RunState::Preparing);
}
