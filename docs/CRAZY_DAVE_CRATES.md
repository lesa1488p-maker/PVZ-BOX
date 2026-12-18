# Crazy Dave crate shop rules

The shop must expose exactly three purchasable entries:
1. Plant crate — 1,000 coins.
2. Gear crate — 5,000 coins.
3. Active-item crate — 10,000 coins.

No legacy shop offers, seed upgrades, individual plants, or other pages should remain visible in Crazy Dave's shop.

## Plant crate
The reward pool consists of plants only. A plant that was an upgrade in the reference game is represented as an ordinary plant entry in this mod; it is not a separate upgrade item and does not upgrade another plant.

Use weighted random selection:
- ordinary plant entry: weight 3
- former-upgrade plant entry: weight 1

This gives each former-upgrade entry one-third the individual chance of an ordinary plant entry when both are present in the same pool. The plant catalog must be populated from the target game's actual plant definitions/unlock state. Do not hard-code guessed plant IDs.

## Other crates
- Gear crate: only the nine defined gear types; duplicates allowed.
- Active-item crate: only Oil, IceShroom, BowlingNut, Hammer and Glove; no duplicates; remove already-owned items from the draw pool.
- Keep gear inventory/equipment and active-item ownership/selection as separate systems.
