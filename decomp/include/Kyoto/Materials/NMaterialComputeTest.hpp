#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsStorageBufferToken;
class CGraphicsTextureToken;
class CVector4f;

namespace NMaterialComputeTest {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_compute_test_params0_data_id();
EMaterialDataId get_compute_test_params1_data_id();
EMaterialDataId get_compute_test_texture0_data_id();
EMaterialDataId get_compute_test_texture1_data_id();
EMaterialDataId get_compute_test_texture2_data_id();
EMaterialDataId get_compute_test_texture3_data_id();
EMaterialDataId get_compute_test_input_buffer_data_id();
EMaterialDataId get_compute_test_output_buffer_data_id();
rstl::single_ptr< CMaterialInstanceData >
build_compute_test_instance(const CVector4f& params, const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                            const rstl::ncrc_ptr< CGraphicsStorageBufferToken >& buffer,
                            const rstl::ncrc_ptr< CGraphicsStorageBufferToken >& buffer2);
rstl::single_ptr< CMaterialInstanceData >
build_indirect_draw_instance(const rstl::ncrc_ptr< CGraphicsStorageBufferToken >& buffer);
rstl::single_ptr< CMaterialInstanceData >
build_indirect_dispatch_producer_instance(uint count,
                                          const rstl::ncrc_ptr< CGraphicsStorageBufferToken >& buffer);
rstl::single_ptr< CMaterialInstanceData >
build_indirect_dispatch_consumer_instance(const rstl::ncrc_ptr< CGraphicsStorageBufferToken >& buffer);
rstl::single_ptr< CMaterialInstanceData >
build_bindless_test_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                             const rstl::ncrc_ptr< CGraphicsTextureToken >& texture2,
                             const rstl::ncrc_ptr< CGraphicsStorageBufferToken >& buffer);
rstl::single_ptr< CMaterialInstanceData >
build_mutable_texture_test_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture);

} // namespace NMaterialComputeTest
