#include "MetroidPrime/Materials/NMaterialBlurFilter.hpp"

#include "Kyoto/Math/CColor4f.hpp"

namespace NMaterialBlurFilter {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x06327796, 0x2fc9, 0x46cc, 0x86, 0x97, 0x88, 0x4f, 0x81, 0xed, 0xd8, 0x17);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_screen_texture_id() { return kMDI_TCH0; }
EMaterialDataId get_params0_id() { return kMDI_CCH0; }

CColor4f build_params0(float x, float y) { return CColor4f(x, y, 0.0f, 0.0f); }

} // namespace NMaterialBlurFilter
