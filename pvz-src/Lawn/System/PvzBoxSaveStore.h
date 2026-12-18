#pragma once

#include "../PvzBoxSave.h"
#include "../../SexierAppFramework/SexierAppBase.h"
#include "../../SexierAppFramework/Buffer.h"
#include "../../SexierAppFramework/Common.h"
#include "../../Sexier.TodLib/TodCommon.h"

#include <filesystem>
#include <system_error>
#include <cstdio>
#include <vector>
#include <utility>

#ifdef _WIN32
#include <windows.h>
#endif

namespace PvZCustom {

inline SexierString ProfilePath(int profileId) {
    return GetAppDataFolder() + StrFormat(_S("userdata/pvz-box-user%d.dat"), profileId);
}

inline bool SaveProfileFile(Sexier::SexierAppBase* app, int profileId, const ShopState& state) {
    if (!app || profileId < 0) return false;

    std::vector<std::uint8_t> bytes;
    if (EncodeSave(state, bytes) != SaveStatus::Ok) return false;

    MkDir(GetAppDataFolder() + _S("userdata"));
    const SexierString path = ProfilePath(profileId);
    const SexierString temp = path + _S(".tmp");
    FILE* file = sexierfopen(temp.c_str(), _S("wb"));
    if (!file) return false;

    const bool written = std::fwrite(bytes.data(), 1, bytes.size(), file) == bytes.size();
    const bool closed = std::fclose(file) == 0;
    if (!written || !closed) {
        app->EraseFile(temp);
        return false;
    }

#ifndef _WIN32
    std::error_code ec;
    std::filesystem::rename(temp.c_str(), path.c_str(), ec);
    const bool replaced = !ec;
#elif defined(_USE_WIDE_STRING)
    const bool replaced = MoveFileExW(temp.c_str(), path.c_str(),
        MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
#else
    const bool replaced = MoveFileExA(temp.c_str(), path.c_str(),
        MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
#endif

    if (!replaced) {
        app->EraseFile(temp);
    }
    return replaced;
}

inline bool LoadProfileFile(Sexier::SexierAppBase* app, int profileId, ShopState& state) {
    if (!app || profileId < 0) return false;

    Sexier::Buffer buffer;
    if (!app->ReadBufferFromFile(ProfilePath(profileId), &buffer, false) ||
        buffer.GetDataLen() <= 0) return false;

    const auto* begin = buffer.GetDataPtr();
    std::vector<std::uint8_t> bytes(begin, begin + buffer.GetDataLen());
    SaveLoadResult loaded = DecodeSave(bytes);
    if (loaded.status != SaveStatus::Ok) return false;

    state = std::move(loaded.state);
    return true;
}

inline void DeleteProfileFile(Sexier::SexierAppBase* app, int profileId) {
    if (!app || profileId < 0) return;
    const SexierString path = ProfilePath(profileId);
    app->EraseFile(path);
    app->EraseFile(path + _S(".tmp"));
}

} // namespace PvZCustom
