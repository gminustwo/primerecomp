#include "Kyoto/Materials/NMaterialFXAA.hpp"

#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector4f.hpp"

namespace NMaterialFXAA {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x22c4b3b9, 0xad19, 0x4f3a, 0xb3, 0xdc, 0x3d, 0xcd, 0xfe, 0xcb, 0xeb, 0xb1);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_fxaa_texture_data_id() { return kMDI_TCH0; }
EMaterialDataId get_fxaa_luma_texture_data_id() { return kMDI_TCH1; }
EMaterialDataId get_fxaa_rcpFrame_data_id() { return kMDI_CCH0; }
EMaterialDataId get_fxaa_rcpFrameOpt_data_id() { return kMDI_CCH1; }

rstl::single_ptr< CMaterialInstanceData >
build_fxaa_instance(EFXAAShaderMode mode, const CVector4f& params, const CVector4f& params2,
                    const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                    const rstl::ncrc_ptr< CGraphicsTextureToken >& texture2) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, mode);
  builder.AddColor(kMDI_CCH0, CColor4f::FromVector4f(params))
      .AddColor(kMDI_CCH1, CColor4f::FromVector4f(params2))
      .AddTextureRaw(kMDI_TCH1, texture)
      .AddTextureRaw(kMDI_TCH0, texture2);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

} // namespace NMaterialFXAA
