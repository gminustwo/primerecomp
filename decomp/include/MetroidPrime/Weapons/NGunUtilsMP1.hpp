#pragma once

#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "types.h"

class CDamageInfoMP1;
class CObjectId;
class CStateManager;
class IMP1EntityBaseGOC;

namespace NGunUtilsMP1 {
int GetRenderSuit(CStateManager& mgr); // the fusion suit's four come after the others
CObjectId get_asset_id_from_name(const char* name);
float get_rate_of_fire(int fps);
CAudioHandle PlaySfx(const CObjectId& sfx, const CObjectId& underwaterSfx, TUniqueId id,
                     bool underwater, bool looped, short pan);
CAudioHandle PlaySfx(const CObjectId& sfx, const IMP1EntityBaseGOC& source, bool underwater,
                     bool looped, short pan);
CAudioHandle PlaySfx(const CObjectId& sfx, bool underwater, bool looped, short pan);
CDamageInfoMP1 ModifyDamageInfo(const CDamageInfoMP1& info, CStateManager& mgr);
} // namespace NGunUtilsMP1
