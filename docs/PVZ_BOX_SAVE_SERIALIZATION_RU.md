# PVZ-BOX save serialization v1

`pvz-src/Lawn/PvzBoxSave.h` adds a standalone binary serializer for permanent PVZ-BOX state.

Saved fields:
- coins;
- gear copy counts and matching star counts;
- owned active items and equipped active item;
- three gear equipment slots;
- owned plant IDs.

The little-endian record contains the `PZBX` magic, format version, values, plant list, and FNV-1a checksum. The decoder rejects unsupported versions, truncation, trailing bytes, checksum mismatch, impossible gear counts, invalid equipment, duplicate/negative plant IDs, and more than 512 plants.

This is a serialization layer only. It does not yet write to `userdata/user{id}.dat` or participate in the game's profile save lifecycle. That integration must be done separately so the original profile format is not corrupted.
