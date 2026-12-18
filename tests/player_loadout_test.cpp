#include "PlayerLoadout.h"
#include <cassert>
using namespace PvZCustom;

int main() {
    ShopState profile;
    profile.ownedPlants = {1,2,3,4,5,6,7};
    assert(AddGear(profile.items, Gear::ExtraSeedSlot));
    PlayerLoadout loadout;
    loadout.plants = {1,2,3,4,5,6,7};
    assert(ValidateLoadout(profile, loadout) == LoadoutError::None);
    assert(UsesShovel(loadout));

    loadout.plants.push_back(1);
    assert(ValidateLoadout(profile, loadout) == LoadoutError::TooManyPlants);
    loadout.plants = {1,2,3,4,5,6,1};
    assert(ValidateLoadout(profile, loadout) == LoadoutError::DuplicatePlant);
    loadout.plants = {1,2,3,4,5,6,99};
    assert(ValidateLoadout(profile, loadout) == LoadoutError::PlantNotOwned);

    assert(AddActive(profile.items, Active::Oil));
    loadout.plants = {1,2,3,4,5,6};
    loadout.activeItem = static_cast<int>(Active::Oil);
    assert(ValidateLoadout(profile, loadout) == LoadoutError::None);
    assert(!UsesShovel(loadout)); // active item replaces the shovel
    loadout.activeItem = static_cast<int>(Active::Hammer);
    assert(ValidateLoadout(profile, loadout) == LoadoutError::ActiveItemNotOwned);

    assert(AddGear(profile.items, Gear::ExtraGearSlot));
    assert(AddGear(profile.items, Gear::ExtraGearSlot));
    assert(AddGear(profile.items, Gear::SunPlus));
    assert(EquipGear(profile.items, 0, static_cast<int>(Gear::SunPlus)));
    loadout.activeItem = -1;
    assert(ValidateLoadout(profile, loadout) == LoadoutError::None);
}
