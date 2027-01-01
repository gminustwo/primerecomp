#include "Kyoto/Materials/NMaterialClearRect.hpp"

#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/STextureUsageInfo.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/MaterialModes.hpp"
#include "Kyoto/Math/CAABox2i.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector4f.hpp"

namespace NMaterialClearRect {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0xcf9529c7, 0x5238, 0x4066, 0x97, 0x8a, 0x89, 0x3b, 0xaa, 0xce, 0x8a, 0xf6);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_clear_rect_bounds_data_id() { return kMDI_CCH2; }
EMaterialDataId get_clear_depth_data_id() { return kMDI_RCH0; }
EMaterialDataId get_clear_color_data_id(uchar index) {
  return index == 0 ? kMDI_CCH0 : index == 1 ? kMDI_CCH1 : EMaterialDataId(-1);
}

EMaterialDataId get_depth_texture_values_data_id() { return kMDI_TCH0; }

rstl::single_ptr< CMaterialInstanceData > build_clear_rect_instance(const CAABox2i& rect, float depth,
                                                                    const CColor4f& color) {
  const CVector4f bounds(rect.GetMinPoint().GetX(), rect.GetMinPoint().GetY(), rect.GetMaxPoint().GetX(),
                         rect.GetMaxPoint().GetY());
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, 0);
  builder.AddColor(kMDI_CCH2, CColor4f::FromVector4f(bounds))
      .AddColor(kMDI_CCH0, color)
      .AddFloat(kMDI_RCH0, depth);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData > build_clear_rect_instance(const CColor4f& color,
                                                                    const CColor4f& color2) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kCRSM_Color0_Color1);
  builder.AddColor(kMDI_CCH0, color).AddColor(kMDI_CCH1, color2);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_copy_depth_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kCRSM_CopyDepthTextureValues);
  builder.AddTextureRaw(kMDI_TCH0, texture,
                        STextureUsageInfo(0, ETextureFilter(0), kTW_Wrap, kTW_Wrap, kTW_Wrap, kTB_None));
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_copy_depth_flip_y_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kCRSM_CopyDepthTextureValues_FlipY);
  builder.AddTextureRaw(kMDI_TCH0, texture,
                        STextureUsageInfo(0, ETextureFilter(0), kTW_Wrap, kTW_Wrap, kTW_Wrap, kTB_None));
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

} // namespace NMaterialClearRect
