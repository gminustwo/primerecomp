#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsStorageBufferToken;

namespace NMaterialLumaUpdate {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_params_data_id();
EMaterialDataId get_coord_source_data_id();
EMaterialDataId get_lightmap_source_data_id();
EMaterialDataId get_frame_source_data_id();
rstl::single_ptr< CMaterialInstanceData >
build_lightmap_update_instance(const rstl::ncrc_ptr< CGraphicsStorageBufferToken >& buffer, uint count,
                               uint count2);
rstl::single_ptr< CMaterialInstanceData >
build_lightmap_texel_update_instance(const rstl::ncrc_ptr< CGraphicsStorageBufferToken >& buffer,
                                     const rstl::ncrc_ptr< CGraphicsStorageBufferToken >& buffer2, uint count,
                                     uint count2, uint count3, uint count4);
rstl::single_ptr< CMaterialInstanceData >
build_frame_update_instance(const rstl::ncrc_ptr< CGraphicsStorageBufferToken >& buffer, uint count,
                            uint count2);

} // namespace NMaterialLumaUpdate
