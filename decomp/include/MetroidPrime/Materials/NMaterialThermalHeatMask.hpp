#pragma once

#include "Kyoto/Materials/MaterialTypes.hpp"
#include "types.h"

class CGuid;
class CMaterialCache;

// Materials that say themselves how hot each spot looks in the thermal visor.
namespace NMaterialThermalHeatMask {

const CGuid& get_material_type();
EMaterialDataId get_gun_clip_plane_id();
bool has_thermal_mask_mtrl(const CMaterialCache& materials);

} // namespace NMaterialThermalHeatMask
