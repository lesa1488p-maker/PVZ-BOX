#pragma once

#include "../PvzBoxSave.h"

namespace Sexier { class SexierAppBase; }

namespace PvZCustom {

bool SaveProfileFile(Sexier::SexierAppBase* app, int profileId, const ShopState& state);
bool LoadProfileFile(Sexier::SexierAppBase* app, int profileId, ShopState& state);
void DeleteProfileFile(Sexier::SexierAppBase* app, int profileId);

} // namespace PvZCustom
