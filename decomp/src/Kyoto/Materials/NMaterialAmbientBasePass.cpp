#include "Kyoto/Materials/NMaterialAmbientBasePass.hpp"

#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/STextureUsageInfo.hpp"
#include "Kyoto/Materials/CMaterialTextureRawData.hpp"
#include "Kyoto/Materials/TMaterialInstanceData_TypedSingle.hpp"

namespace NMaterialAmbientBasePass {

static const STextureUsageInfo skGBufferUsage(0, ETextureFilter(0), kTW_Wrap, kTW_Wrap, kTW_Wrap, kTB_None);

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x77e7137b, 0xc92a, 0x405d, 0x82, 0x71, 0x3b, 0xcc, 0xe7, 0x3a, 0xb3, 0x57);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_ambient_source_data_id() { return kMDI_ALLD; }
EMaterialDataId get_gbuffer_mtrl_data_id() { return kMDI_GBUF; }

rstl::auto_ptr< CMaterialInstanceData >
build_partial_instance_data(const rstl::ncrc_ptr< CGraphicsTextureToken >& gbuffer) {
  return rstl::auto_ptr< CMaterialInstanceData >(
      new ("NA", nullptr) TMaterialInstanceData_TypedSingle< CMaterialTextureRawData >(
          get_function_desc().mTypeId, TMaterialFlags(), get_gbuffer_mtrl_data_id(), gbuffer,
          skGBufferUsage));
}

} // namespace NMaterialAmbientBasePass
