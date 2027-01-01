#include "Kyoto/Materials/NMaterialLavaSurface.hpp"

namespace NMaterialLavaSurface {

CGuid get_mtrl_typeId() {
  return CGuid(0x7e2dfa18, 0xe55a, 0x41d1, 0xab, 0xca, 0x27, 0xd4, 0xbb, 0xc1, 0x92, 0x1a);
}

EMaterialDataId get_color_map_id() { return kMDI_BCLR; }
EMaterialDataId get_flow_map_id() { return kMDI_TCH2; }
EMaterialDataId get_source_flow_map_id() { return kMDI_TCH3; }
EMaterialDataId get_noise_map_id() { return kMDI_TCH1; }
EMaterialDataId get_height_map_id() { return kMDI_TCH0; }
EMaterialDataId get_params0_id() { return kMDI_CCH0; }
EMaterialDataId get_params1_id() { return kMDI_CCH1; }
EMaterialDataId get_surface_params_id() { return kMDI_WATR; }

} // namespace NMaterialLavaSurface
