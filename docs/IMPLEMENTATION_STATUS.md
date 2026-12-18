# Custom items — implementation status

## Core rules now encoded
- Exactly three Crazy Dave shop crates: Plants (1000), Gear (5000), Active (10000).
- Former plant upgrades are normal standalone plant entries, not upgrade items.
- Plant crate integer weights: normal plant 3, former upgrade 1.
- Gear duplicates allowed; Start Plus has a hard maximum of three copies.
- Active items are unique and already-owned items are excluded from the active crate pool.
- Start Plus adds 25 starting sun per copy to the base 50.

## Tests
A C++17 test compiled with g++ and passed. Across 400,000 deterministic draws, the observed normal/former-upgrade ratio was 2.97559, consistent with the target 3:1 weight ratio.

## Not yet integrated
The real plant catalog/unlock filtering, the full Crazy Dave shop rendering and input code, save-file persistence/migration, gear effects, active-item gameplay and final executable build are still outstanding. The reference Mixed Bag archive is a binary distribution and does not provide editable source for its custom systems.
