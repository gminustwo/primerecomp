#include "Kyoto/Materials/NMaterialLumaStats.hpp"

#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/MaterialModes.hpp"
#include "Kyoto/Math/CColor4f.hpp"

namespace NMaterialLumaStats {

static const CColor4f skBlack(0.0f, 0.0f, 0.0f, 1.0f);

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0xf01ecbca, 0x7433, 0x453f, 0x94, 0xb7, 0xf9, 0x6e, 0x93, 0x84, 0x4e, 0x9b);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_luma_stats_texture_data_id() { return kMDI_TCH0; }
EMaterialDataId get_luma_stats_params0_data_id() { return kMDI_CCH0; }

rstl::single_ptr< CMaterialInstanceData >
build_luma_stats_calc_luma_copy_rgb_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kLSSM_CalcLumaCopyRgb);
  builder.AddTextureRaw(kMDI_TCH0, texture);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_luma_stats_calc_mean_variance_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kLSSM_CalcLumaMeanVariance);
  builder.AddTextureRaw(kMDI_TCH0, texture);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_luma_stats_reduce_mean_variance_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kLSSM_ReduceMeanVariance);
  builder.AddTextureRaw(kMDI_TCH0, texture).AddColor(kMDI_CCH0, skBlack);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

} // namespace NMaterialLumaStats
