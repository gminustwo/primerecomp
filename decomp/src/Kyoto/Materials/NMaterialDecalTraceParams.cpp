#include "Kyoto/Materials/NMaterialDecalTraceParams.hpp"

namespace NMaterialDecalTraceParams {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x02dedb23, 0x8de6, 0x4d1d, 0x90, 0x21, 0x1e, 0x21, 0x4f, 0xd3, 0xe9, 0x52);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

} // namespace NMaterialDecalTraceParams
