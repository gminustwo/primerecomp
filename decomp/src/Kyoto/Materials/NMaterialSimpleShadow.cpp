#include "Kyoto/Materials/NMaterialSimpleShadow.hpp"

#include "Kyoto/Materials/CMaterialIntData.hpp"
#include "Kyoto/Materials/CMaterialScalarData.hpp"
#include "Kyoto/Materials/CMaterialTextureTokenData.hpp"
#include "Kyoto/Materials/CSimpleShadowMaterialData.hpp"
#include "rstl/vector.hpp"

namespace NMaterialSimpleShadow {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0xf3257d58, 0x10ed, 0x4231, 0x93, 0xa7, 0x4c, 0x81, 0xbe, 0xdb, 0x6e, 0xa9);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_simple_shadow_texture_data_id() { return kMDI_TCH0; }
EMaterialDataId get_simple_shadow_opacity_data_id() { return kMDI_RCH0; }
EMaterialDataId get_simple_shadow_bounds_data_id() { return kMDI_XCH0; }

rstl::single_ptr< CMaterialInstanceData >
build_simple_shadow_instance(rstl::single_ptr< CMaterialTextureTokenData >&& texture,
                             rstl::single_ptr< CMaterialScalarData >&& opacity,
                             rstl::single_ptr< CSimpleShadowMaterialData >&& bounds) {
  CMaterialData* mode = new ("NA", nullptr) CMaterialIntData(kMDI_SHID, 0);
  CMaterialData* const items[] = {mode, texture.release(), opacity.release(), bounds.release()};
  rstl::vector< CMaterialData* > data(items, items + 4, rstl::rmemory_allocator());
  return rstl::single_ptr< CMaterialInstanceData >(new ("NA", nullptr) CMaterialInstanceData_Sorted(
      get_function_desc().mTypeId, TMaterialFlags(), rstl::move(data)));
}

} // namespace NMaterialSimpleShadow
