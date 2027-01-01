#include "Kyoto/Materials/NMaterialProbeLighting.hpp"

#include "Kyoto/Materials/CLightProbeMaterialData.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Math/CColor4f.hpp"

namespace NMaterialProbeLighting {

static const CColor4f skBlack(0.0f, 0.0f, 0.0f, 1.0f);

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x33e72f05, 0x2050, 0x48f7, 0x9d, 0xf7, 0x10, 0xff, 0x85, 0x65, 0xc7, 0x99);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_probe_lighting_probe_data_id() { return kMDI_BLPD; }

rstl::single_ptr< CMaterialInstanceData > build_probe_lighting_instance(EProbeLightingShaderMode mode) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, mode);
  builder.AddColor(kMDI_DIFC, skBlack);
  if (mode == kPLSM_UniformFull || mode == kPLSM_UniformAmbientOnly) {
    builder.EmplaceComplexData< CLightProbeMaterialData >(kMDI_BLPD);
  }
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

} // namespace NMaterialProbeLighting
