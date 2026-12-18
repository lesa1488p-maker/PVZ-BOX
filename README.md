# PVZ-BOX

PVZ-BOX is a roguelike-mode development project for Plants vs. Zombies.

## Current code

The branch `custom-items-prototype` contains standalone C++17 systems for:

- permanent gear inventory, duplicate/star limits and equipment;
- equipped gear effects;
- the three Crazy Dave crates and transactional currency deduction;
- active-item targeting/cooldowns and the shovel-replacement rule;
- pre-round plant/gear/active-item loadout validation;
- independent session modifier rolls and per-zombie Giga rolls;
- point-budget random wave planning;
- 25-round session progression and round rewards;
- versioned save serialization and separate per-profile file storage.

## Run logic tests

Requirements: CMake 3.16+ and a C++17 compiler.

```sh
cmake -S . -B build -DCMAKE_CXX_FLAGS="-Wall -Wextra -Werror"
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

GitHub Actions runs the same checks for pushes and pull requests to this branch.

## Engine integration status

The standalone logic is not the complete playable mod. It does not yet draw the new UI, spawn the planned waves in Board, alter the board grid, apply all item effects to live game objects, or provide a built game executable.

The original game source archive is not stored in this repository. The PlayerInfo save-lifecycle hook is provided as `integration/PLAYERINFO_SAVE_HOOKS.patch`; apply it to the matching source tree after copying the PVZ-BOX headers and save-store files into their documented paths.

See `docs/TECHNICAL_STATUS_RU.md` for the current technical boundaries.
