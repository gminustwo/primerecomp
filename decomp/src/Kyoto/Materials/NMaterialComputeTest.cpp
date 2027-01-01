#include "Kyoto/Materials/NMaterialComputeTest.hpp"

#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/CMaterialStorageBufferData.hpp"
#include "Kyoto/Materials/MaterialModes.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector4f.hpp"

namespace NMaterialComputeTest {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x9531c169, 0x5ff0, 0x44ff, 0xaa, 0xcf, 0xfd, 0xfe, 0xeb, 0x0a, 0xca, 0xa2);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

EMaterialDataId get_compute_test_params0_data_id() { return kMDI_CCH0; }
EMaterialDataId get_compute_test_params1_data_id() { return kMDI_CCH1; }
EMaterialDataId get_compute_test_texture0_data_id() { return kMDI_TCH0; }
EMaterialDataId get_compute_test_texture1_data_id() { return kMDI_TCH1; }
EMaterialDataId get_compute_test_texture2_data_id() { return kMDI_TCH3; }
EMaterialDataId get_compute_test_texture3_data_id() { return kMDI_TCH4; }
EMaterialDataId get_compute_test_input_buffer_data_id() { return kMDI_XCH0; }
EMaterialDataId get_compute_test_output_buffer_data_id() { return kMDI_XCH1; }

rstl::single_ptr< CMaterialInstanceData >
build_compute_test_instance(const CVector4f& params, const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                            const rstl::ncrc_ptr< CGraphicsStorageBufferToken >& buffer,
                            const rstl::ncrc_ptr< CGraphicsStorageBufferToken >& buffer2) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kCTSM_ComputeTest);
  builder.AddColor(kMDI_CCH0, CColor4f::FromVector4f(params))
      .AddTextureRaw(kMDI_TCH0, texture)
      .EmplaceComplexData< CMaterialStorageBufferData >(kMDI_XCH0, buffer)
      .EmplaceComplexData< CMaterialStorageBufferData >(kMDI_XCH1, buffer2);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_indirect_draw_instance(const rstl::ncrc_ptr< CGraphicsStorageBufferToken >& buffer) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kCTSM_IndirectDrawTest);
  builder.EmplaceComplexData< CMaterialStorageBufferData >(kMDI_XCH1, buffer);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_indirect_dispatch_producer_instance(uint count,
                                          const rstl::ncrc_ptr< CGraphicsStorageBufferToken >& buffer) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kCTSM_IndirectDispatchProducerTest);
  builder.AddColor(kMDI_CCH1, CColor4f(float(count), 0.0f, 0.0f, 0.0f))
      .EmplaceComplexData< CMaterialStorageBufferData >(kMDI_XCH1, buffer);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_indirect_dispatch_consumer_instance(const rstl::ncrc_ptr< CGraphicsStorageBufferToken >& buffer) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kCTSM_IndirectDispatchConsumerTest);
  builder.EmplaceComplexData< CMaterialStorageBufferData >(kMDI_XCH1, buffer);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_bindless_test_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                             const rstl::ncrc_ptr< CGraphicsTextureToken >& texture2,
                             const rstl::ncrc_ptr< CGraphicsStorageBufferToken >& buffer) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kCTSM_BindlessTextureTest);
  builder.AddTextureRaw(kMDI_TCH1, texture)
      .AddTextureRaw(kMDI_TCH3, texture2)
      .EmplaceComplexData< CMaterialStorageBufferData >(kMDI_XCH1, buffer);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

rstl::single_ptr< CMaterialInstanceData >
build_mutable_texture_test_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, kCTSM_MutableTextureTest);
  builder.AddTextureRaw(kMDI_TCH4, texture);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

} // namespace NMaterialComputeTest
