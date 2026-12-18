#pragma once

#include "PvzBoxSave.h"

class LawnApp;

namespace PvZCustom {

bool SaveProfileFile(LawnApp* app, const ShopState& state);
bool LoadProfileFile(LawnApp* app, ShopState& state);

} // namespace PvZCustom
