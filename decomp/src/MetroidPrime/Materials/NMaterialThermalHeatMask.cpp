#include "MetroidPrime/Materials/NMaterialThermalHeatMask.hpp"

#include "Kyoto/Graphics/CMaterialCache.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"

namespace NMaterialThermalHeatMask {

namespace {
const CGuid skTypeId(0x7bb83c13, 0x06c4, 0x455c, 0xa5, 0x4d, 0x8a, 0x10, 0x5e, 0xf5, 0x73, 0x36);
}

const CGuid& get_material_type() { return skTypeId; }

EMaterialDataId get_gun_clip_plane_id() { return EMaterialDataId(0x35); }

bool has_thermal_mask_mtrl(const CMaterialCache& materials) {
  const TMaterialHandle material = CMaterialExec::RetrieveCachedMaterialHandleByTypeId(get_material_type());
  return material != -1 && materials.AnyHasMtrlType(material);
}

} // namespace NMaterialThermalHeatMask
