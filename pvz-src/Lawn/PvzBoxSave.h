#pragma once

#include "CrateShop.h"
#include <array>
#include <cstdint>
#include <limits>
#include <vector>

namespace PvZCustom {

inline constexpr std::uint32_t SaveMagic = 0x58425A50; // "PZBX" little-endian
inline constexpr std::uint16_t SaveVersion = 1;
inline constexpr std::size_t MaxSavedPlants = 512;

enum class SaveStatus : std::uint8_t {
    Ok, TooLarge, BadMagic, UnsupportedVersion, Truncated, BadChecksum, InvalidData
};

struct SaveLoadResult {
    SaveStatus status = SaveStatus::InvalidData;
    ShopState state;
};

inline void SaveWriteU16(std::vector<std::uint8_t>& out, std::uint16_t v) {
    out.push_back(static_cast<std::uint8_t>(v));
    out.push_back(static_cast<std::uint8_t>(v >> 8));
}
inline void SaveWriteU32(std::vector<std::uint8_t>& out, std::uint32_t v) {
    for (int i = 0; i < 4; ++i) out.push_back(static_cast<std::uint8_t>(v >> (i * 8)));
}
inline std::uint16_t SaveReadU16(const std::vector<std::uint8_t>& in, std::size_t& p) {
    const auto v = static_cast<std::uint16_t>(in[p]) |
                   static_cast<std::uint16_t>(static_cast<std::uint16_t>(in[p + 1]) << 8);
    p += 2;
    return v;
}
inline std::uint32_t SaveReadU32(const std::vector<std::uint8_t>& in, std::size_t& p) {
    std::uint32_t v = 0;
    for (int i = 0; i < 4; ++i) v |= static_cast<std::uint32_t>(in[p++]) << (i * 8);
    return v;
}
inline std::uint32_t SaveChecksum(const std::vector<std::uint8_t>& bytes,
                                  std::size_t length) {
    std::uint32_t hash = 2166136261u;
    for (std::size_t i = 0; i < length; ++i) {
        hash ^= bytes[i];
        hash *= 16777619u;
    }
    return hash;
}

inline bool IsValidSaveState(const ShopState& state) {
    if (state.coins < 0 || state.ownedPlants.size() > MaxSavedPlants) return false;
    for (std::size_t i = 0; i < state.items.gearCopies.size(); ++i) {
        if (state.items.gearCopies[i] > MaxGearCopies(static_cast<Gear>(i))) return false;
        if (state.items.gearStars[i] != state.items.gearCopies[i]) return false;
    }
    for (int i = 0; i < static_cast<int>(Active::Count); ++i) {
        if (state.items.activeOwned[static_cast<std::size_t>(i)] > 1) return false;
    }
    if (state.items.equippedActive < -1 ||
        state.items.equippedActive >= static_cast<int>(Active::Count)) return false;
    if (state.items.equippedActive >= 0 &&
        !state.items.activeOwned[static_cast<std::size_t>(state.items.equippedActive)]) return false;

    for (std::size_t i = 0; i < state.items.equippedGears.size(); ++i) {
        const int gear = state.items.equippedGears[i];
        if (gear < -1 || gear >= static_cast<int>(Gear::Count)) return false;
        if (i >= static_cast<std::size_t>(GearSlotCount(state.items)) && gear != -1) return false;
        if (gear >= 0 && state.items.gearCopies[static_cast<std::size_t>(gear)] == 0) return false;
        for (std::size_t j = 0; j < i; ++j)
            if (gear >= 0 && state.items.equippedGears[j] == gear) return false;
    }

    for (std::size_t i = 0; i < state.ownedPlants.size(); ++i) {
        if (state.ownedPlants[i] < 0) return false;
        for (std::size_t j = 0; j < i; ++j)
            if (state.ownedPlants[j] == state.ownedPlants[i]) return false;
    }
    return true;
}

inline SaveStatus EncodeSave(const ShopState& state, std::vector<std::uint8_t>& out) {
    if (!IsValidSaveState(state)) return SaveStatus::InvalidData;

    std::vector<std::uint8_t> data;
    SaveWriteU32(data, SaveMagic);
    SaveWriteU16(data, SaveVersion);
    SaveWriteU32(data, static_cast<std::uint32_t>(state.coins));

    for (auto copies : state.items.gearCopies) data.push_back(copies);
    std::uint8_t activeMask = 0;
    for (std::size_t i = 0; i < state.items.activeOwned.size(); ++i)
        if (state.items.activeOwned[i]) activeMask |= static_cast<std::uint8_t>(1u << i);
    data.push_back(activeMask);
    data.push_back(static_cast<std::uint8_t>(state.items.equippedActive + 1));
    for (int gear : state.items.equippedGears)
        data.push_back(static_cast<std::uint8_t>(gear + 1));

    SaveWriteU16(data, static_cast<std::uint16_t>(state.ownedPlants.size()));
    for (int plant : state.ownedPlants) SaveWriteU32(data, static_cast<std::uint32_t>(plant));
    SaveWriteU32(data, SaveChecksum(data, data.size()));
    out.swap(data);
    return SaveStatus::Ok;
}

inline SaveLoadResult DecodeSave(const std::vector<std::uint8_t>& data) {
    SaveLoadResult result;
    constexpr std::size_t FixedBytes = 4 + 2 + 4 +
        static_cast<std::size_t>(Gear::Count) + 1 + 1 + 3 + 2 + 4;
    if (data.size() < FixedBytes) { result.status = SaveStatus::Truncated; return result; }

    std::size_t p = 0;
    if (SaveReadU32(data, p) != SaveMagic) { result.status = SaveStatus::BadMagic; return result; }
    if (SaveReadU16(data, p) != SaveVersion) { result.status = SaveStatus::UnsupportedVersion; return result; }

    const std::uint32_t coins = SaveReadU32(data, p);
    if (coins > static_cast<std::uint32_t>(std::numeric_limits<int>::max())) {
        result.status = SaveStatus::InvalidData; return result;
    }
    result.state.coins = static_cast<int>(coins);

    for (auto& copies : result.state.items.gearCopies) copies = data[p++];
    for (std::size_t i = 0; i < result.state.items.gearStars.size(); ++i)
        result.state.items.gearStars[i] = result.state.items.gearCopies[i];

    const std::uint8_t activeMask = data[p++];
    if ((activeMask >> static_cast<int>(Active::Count)) != 0) {
        result.status = SaveStatus::InvalidData; return result;
    }
    for (std::size_t i = 0; i < result.state.items.activeOwned.size(); ++i)
        result.state.items.activeOwned[i] = (activeMask & (1u << i)) != 0;

    result.state.items.equippedActive = static_cast<int>(data[p++]) - 1;
    for (int& gear : result.state.items.equippedGears) gear = static_cast<int>(data[p++]) - 1;

    const std::uint16_t plantCount = SaveReadU16(data, p);
    if (plantCount > MaxSavedPlants) { result.status = SaveStatus::InvalidData; return result; }
    const std::size_t expectedSize = p + static_cast<std::size_t>(plantCount) * 4 + 4;
    if (data.size() < expectedSize) { result.status = SaveStatus::Truncated; return result; }
    if (data.size() != expectedSize) { result.status = SaveStatus::InvalidData; return result; }

    result.state.ownedPlants.reserve(plantCount);
    for (std::uint16_t i = 0; i < plantCount; ++i) {
        const std::uint32_t plant = SaveReadU32(data, p);
        if (plant > static_cast<std::uint32_t>(std::numeric_limits<int>::max())) {
            result.status = SaveStatus::InvalidData; return result;
        }
        result.state.ownedPlants.push_back(static_cast<int>(plant));
    }

    const std::uint32_t storedChecksum = SaveReadU32(data, p);
    if (storedChecksum != SaveChecksum(data, data.size() - 4)) {
        result.status = SaveStatus::BadChecksum; return result;
    }
    if (!IsValidSaveState(result.state)) {
        result.status = SaveStatus::InvalidData; return result;
    }

    result.status = SaveStatus::Ok;
    return result;
}

} // namespace PvZCustom
