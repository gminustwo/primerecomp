#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialModes.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsStorageBufferToken;

namespace NMaterialTerrainClutterInstances {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_terrain_clutter_source_id();
rstl::single_ptr< CMaterialInstanceData >
build_stream_out_material(const rstl::ncrc_ptr< CGraphicsStorageBufferToken >& buffer,
                          EClutterInstanceMode mode);

} // namespace NMaterialTerrainClutterInstances
