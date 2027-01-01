#include "Kyoto/Materials/NMaterialHeightfield.hpp"

#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/STextureUsageInfo.hpp"
#include "Kyoto/Materials/CHeightfieldMaterialData.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"

namespace NMaterialHeightfield {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0xc39df55f, 0xece5, 0x43ba, 0xbc, 0x69, 0xac, 0x51, 0xf4, 0xe6, 0x83, 0x1e);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

rstl::single_ptr< CMaterialInstanceData > build_material_instance(const CToken& texture) {
  CMaterialInstanceDataBuilder builder;
  builder.AddTextureToken(kMDI_TCH5, TCachedToken< CGraphicsTextureToken >(texture), STextureUsageInfo())
      .EmplaceComplexData< CHeightfieldMaterialData >(kMDI_XCH1, SHeightfieldDataPOD());
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

EMaterialDataId get_heightmap_id() { return kMDI_TCH5; }
EMaterialDataId get_uniform_data_id() { return kMDI_XCH1; }

} // namespace NMaterialHeightfield
