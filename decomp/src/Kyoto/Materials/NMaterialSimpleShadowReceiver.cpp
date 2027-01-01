#include "Kyoto/Materials/NMaterialSimpleShadowReceiver.hpp"

#include "Kyoto/Materials/CMaterialIntData.hpp"
#include "Kyoto/Materials/CSimpleShadowMaterialData.hpp"
#include "rstl/vector.hpp"

namespace NMaterialSimpleShadowReceiver {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0xa80005a5, 0x93f0, 0x4ecd, 0x88, 0x41, 0xae, 0xcf, 0x86, 0x06, 0x6f, 0x9c);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_simple_shadow_texture_data_id() { return kMDI_TCH0; }
EMaterialDataId get_simple_shadow_projected_receiver_data_id() { return kMDI_XCH0; }

rstl::single_ptr< CMaterialInstanceData > build_projected_simple_shadow_receiver_instance(
    rstl::single_ptr< CProjectedSimpleShadowMaterialData >&& shadow,
    rstl::single_ptr< CMaterialTextureData >&& texture) {
  CMaterialData* mode = new ("NA", nullptr) CMaterialIntData(kMDI_SHID, 0);
  CMaterialData* const items[] = {mode, shadow.release(), texture.release()};
  rstl::vector< CMaterialData* > data(items, items + 3, rstl::rmemory_allocator());
  return rstl::single_ptr< CMaterialInstanceData >(new ("NA", nullptr) CMaterialInstanceData_Sorted(
      get_function_desc().mTypeId, TMaterialFlags(), rstl::move(data)));
}

} // namespace NMaterialSimpleShadowReceiver
