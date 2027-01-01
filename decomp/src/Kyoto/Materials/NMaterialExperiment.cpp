#include "Kyoto/Materials/NMaterialExperiment.hpp"

namespace NMaterialExperiment {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x9d41fcc0, 0x1ae3, 0x4439, 0xa8, 0x82, 0xa1, 0xd0, 0xf0, 0x93, 0x8b, 0x8a);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

} // namespace NMaterialExperiment
