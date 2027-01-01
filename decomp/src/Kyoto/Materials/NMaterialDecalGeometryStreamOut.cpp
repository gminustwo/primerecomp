#include "Kyoto/Materials/NMaterialDecalGeometryStreamOut.hpp"

#include "Kyoto/Graphics/CGraphicsStorageBufferToken.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/CMaterialStorageBufferData.hpp"
#include "Kyoto/Materials/TPODMaterialData.hpp"
#include "rstl/ncrc_ptr.hpp"

namespace NMaterialDecalGeometryStreamOut {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0xd655ddef, 0x21a8, 0x4b5b, 0xad, 0xa3, 0xff, 0x1c, 0x74, 0xea, 0xc8, 0x42);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

SDecalStreamOutParams::SDecalStreamOutParams()
: x0_(CVector4f::skZeroVector)
, mPlanes{CVector4f::skZeroVector, CVector4f::skZeroVector, CVector4f::skZeroVector,
          CVector4f::skZeroVector, CVector4f::skZeroVector, CVector4f::skZeroVector}
, mBasePlane(CVector4f::skZeroVector)
, mOrigin(CVector4f::skZeroVector)
, mAxisU(CVector4f::skZeroVector)
, mAxisV(CVector4f::skZeroVector)
, mNormalThreshold(0.f) {}

EMaterialDataId get_mode_id() { return kMDI_SHID; }
EMaterialDataId get_params_id() { return kMDI_XCH0; }
EMaterialDataId get_storage_buffer_id() { return kMDI_XCH1; }

rstl::single_ptr< CMaterialInstanceData > build_instance(EDecalGeometryStreamOutMode mode) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(get_mode_id(), mode)
      .EmplaceComplexData< TPODMaterialData< SDecalStreamOutParams > >(get_params_id(), SDecalStreamOutParams());
  if (mode == kDGSOM_GeometryOutput_GPUParams) {
    builder.EmplaceComplexData< CMaterialStorageBufferData >(get_storage_buffer_id(),
                                                             rstl::ncrc_ptr< CGraphicsStorageBufferToken >());
  }
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

SDecalStreamOutParams* params(CMaterialInstanceData& material) {
  CMaterialData* const data = material.ComplexData(get_params_id());
  return data != nullptr ? &static_cast< TPODMaterialData< SDecalStreamOutParams >* >(data)->Get() : nullptr;
}

} // namespace NMaterialDecalGeometryStreamOut
