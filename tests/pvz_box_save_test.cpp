#include "PvzBoxSave.h"
#include <cassert>
#include <cstdint>
#include <vector>
using namespace PvZCustom;

int main() {
    ShopState source;
    source.coins = 123456;
    assert(AddGear(source.items, Gear::SunPlus));
    assert(AddGear(source.items, Gear::Chocolate));
    assert(AddGear(source.items, Gear::Chocolate));
    assert(AddActive(source.items, Active::Glove));
    assert(EquipActive(source.items, static_cast<int>(Active::Glove)));
    assert(EquipGear(source.items, 0, static_cast<int>(Gear::Chocolate)));
    source.ownedPlants = {1, 4, 19, 205};

    std::vector<std::uint8_t> bytes;
    assert(EncodeSave(source, bytes) == SaveStatus::Ok);
    auto loaded = DecodeSave(bytes);
    assert(loaded.status == SaveStatus::Ok);
    assert(loaded.state.coins == source.coins);
    assert(loaded.state.items.gearCopies == source.items.gearCopies);
    assert(loaded.state.items.activeOwned == source.items.activeOwned);
    assert(loaded.state.items.equippedActive == source.items.equippedActive);
    assert(loaded.state.items.equippedGears == source.items.equippedGears);
    assert(loaded.state.ownedPlants == source.ownedPlants);

    auto damaged = bytes;
    damaged[8] ^= 0x20;
    assert(DecodeSave(damaged).status == SaveStatus::BadChecksum);

    auto truncated = bytes;
    truncated.pop_back();
    assert(DecodeSave(truncated).status == SaveStatus::Truncated);

    auto badMagic = bytes;
    badMagic[0] = 0;
    assert(DecodeSave(badMagic).status == SaveStatus::BadMagic);

    ShopState invalid;
    invalid.items.gearCopies[static_cast<std::size_t>(Gear::SunPlus)] = 2;
    invalid.items.gearStars[static_cast<std::size_t>(Gear::SunPlus)] = 2;
    assert(EncodeSave(invalid, bytes) == SaveStatus::InvalidData);
}
