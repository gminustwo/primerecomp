#include "Kyoto/Materials/NMaterialHistogram.hpp"

#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector4f.hpp"

namespace NMaterialHistogram {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x24d245c8, 0xb540, 0x4cbb, 0xa4, 0x6c, 0xfc, 0xf3, 0xfb, 0xae, 0x3f, 0x6b);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_histogram_texture_id() { return kMDI_TCH0; }
EMaterialDataId get_histogram_range_id() { return kMDI_CCH0; }
EMaterialDataId get_histogram_value_scale_id() { return kMDI_CCH1; }

rstl::single_ptr< CMaterialInstanceData >
build_histogram_instance(const CVector4f& params, const CVector4f& params2,
                         const rstl::ncrc_ptr< CGraphicsTextureToken >& texture) {
  CMaterialInstanceDataBuilder builder;
  builder.AddColor(kMDI_CCH1, CColor4f::FromVector4f(params))
      .AddColor(kMDI_CCH0, CColor4f::FromVector4f(params2))
      .AddTextureRaw(kMDI_TCH0, texture);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_luminance_histogram_instance(const CVector4f& params,
                                   const rstl::ncrc_ptr< CGraphicsTextureToken >& texture) {
  CMaterialInstanceDataBuilder builder;
  builder.AddColor(kMDI_CCH0, CColor4f::FromVector4f(params)).AddTextureRaw(kMDI_TCH0, texture);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

} // namespace NMaterialHistogram
