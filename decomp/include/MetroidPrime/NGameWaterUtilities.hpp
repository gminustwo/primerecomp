#pragma once

#include "Kyoto/Graphics/SWaterialMaterialCreateData.hpp"

class CAABox;
class CColor4f16;
class CStateManager;
class CVector3f;
class CWaterRenderVolumeGOC;
struct SLdrWaterMaterialData;
struct SLdrWaterWaveParams;

namespace NGameWaterUtilities {

SWaterialMaterialCreateData get_material_create_data(const SLdrWaterMaterialData& material,
                                                     const SLdrWaterWaveParams& wave0,
                                                     const SLdrWaterWaveParams& wave1);
// The first one, or null.
const CWaterRenderVolumeGOC* get_intersecting_water_volume(const CStateManager& mgr, const CAABox& bounds);
const CWaterRenderVolumeGOC* get_intersecting_water_curtain(const CStateManager& mgr, const CAABox& bounds);
// The point on the nearest surface above or below, and the color of that water; for what doesn't know the state
// manager's type.
bool get_water_info_eval_proxy(const void* mgr, const CVector3f& position, CVector3f& surface, CColor4f16& color);

} // namespace NGameWaterUtilities
