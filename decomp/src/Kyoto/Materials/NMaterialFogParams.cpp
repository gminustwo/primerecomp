#include "Kyoto/Materials/NMaterialFogParams.hpp"

#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/MaterialModes.hpp"
#include "Kyoto/Math/CColor4f.hpp"

namespace NMaterialFogParams {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x799bca41, 0x5291, 0x4c97, 0x82, 0xeb, 0xd2, 0x36, 0x5c, 0xc4, 0xba, 0x14);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_fog_params_offset_data_id() { return kMDI_CCH0; }

rstl::single_ptr< CMaterialInstanceData > build_fog_params_unknown_instance() {
  return rstl::single_ptr< CMaterialInstanceData >(
      NEW CMaterialInstanceData_Query(get_function_desc().mTypeId, TMaterialFlags()));
}

rstl::single_ptr< CMaterialInstanceData > build_fog_params_fog_volume_instance(EFogParamsShaderMode mode) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, mode);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData > build_fog_params_water_volume_instance(float amount) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kFPSM_WaterVolume);
  builder.AddColor(kMDI_CCH0, CColor4f(amount, 0.0f, 0.0f, 0.0f));
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

} // namespace NMaterialFogParams
