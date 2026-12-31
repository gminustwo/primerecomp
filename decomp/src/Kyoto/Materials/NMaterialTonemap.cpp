#include "Kyoto/Materials/NMaterialTonemap.hpp"

#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/STonemapParams.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector4f.hpp"

namespace NMaterialTonemap {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x3ce2c66a, 0x6425, 0x42b6, 0xb3, 0xf6, 0xd8, 0x6f, 0xef, 0xdb, 0xc4, 0x2f);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_flags_data_id() { return kMDI_ICH0; }
EMaterialDataId get_exposure_params_data_id() { return kMDI_CCH0; }
EMaterialDataId get_toe_curve_params_data_id() { return kMDI_CCH1; }
EMaterialDataId get_mid_line_params_data_id() { return kMDI_CCH2; }
EMaterialDataId get_shoulder_curve_params_data_id() { return kMDI_CCH3; }
EMaterialDataId get_heatmap_params_data_id0() { return kMDI_CCH5; }
EMaterialDataId get_heatmap_params_data_id1() { return kMDI_CCH6; }
EMaterialDataId get_source_texture_data_id() { return kMDI_TCH0; }
EMaterialDataId get_color_grade_params_data_id() { return kMDI_CCH4; }
EMaterialDataId get_color_grade_lut_data_id() { return kMDI_TCH1; }
EMaterialDataId get_color_accessibility_lut_data_id() { return kMDI_TCH2; }

rstl::single_ptr< CMaterialInstanceData >
build_piecewise_filmic_instance(const rstl::enum_bit_field< EFeatureFlag, int, EFeatureFlag(1) >& features,
                                const STonemapEvalParams& params,
                                const rstl::ncrc_ptr< CGraphicsTextureToken >& texture) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_ICH0, features.GetBits())
      .AddColor(kMDI_CCH0, CColor4f::FromVector4f(params.mExposures))
      .AddColor(kMDI_CCH1, CColor4f::FromVector4f(params.mToeCurve))
      .AddColor(kMDI_CCH2, CColor4f::FromVector4f(params.mMidLine))
      .AddColor(kMDI_CCH3, CColor4f::FromVector4f(params.mShoulderCurve))
      .AddTextureRaw(kMDI_TCH0, texture);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

} // namespace NMaterialTonemap
