#include "Kyoto/Materials/NMaterialSimpleColor.hpp"

#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/MaterialModes.hpp"
#include "Kyoto/Math/CColor4f.hpp"

namespace NMaterialSimpleColor {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x6af48834, 0xcf29, 0x4922, 0xbc, 0xfa, 0x60, 0x65, 0x9a, 0xed, 0x1e, 0x6d);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_color_sample_data_id() { return kMDI_CCH0; }

rstl::single_ptr< CMaterialInstanceData > build_color_sample_instance(const CColor4f& color) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kSCSM_Transformed_UniformColor);
  builder.AddColor(kMDI_CCH0, color);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData > build_highlight_color_sample_instance(const CColor4f& color) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kSCSM_Transformed_UniformColor_AdditiveAlpha);
  builder.AddColor(kMDI_CCH0, color);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData > build_color_sample_untransformed_instance(const CColor4f& color) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kSCSM_Untransformed_UniformColor);
  builder.AddColor(kMDI_CCH0, color);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData > build_vertex_color_sample_instance() {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kSCSM_Transformed_VertexColor);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData > build_vertex_color_sample_output_luminance_instance() {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kSCSM_Transformed_VertexColor_LuminanceOutput);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData > build_vertex_color_uniform_color_instance(const CColor4f& color) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kSCSM_Transformed_VertexColor_UniformColor);
  builder.AddColor(kMDI_CCH0, color);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

} // namespace NMaterialSimpleColor
