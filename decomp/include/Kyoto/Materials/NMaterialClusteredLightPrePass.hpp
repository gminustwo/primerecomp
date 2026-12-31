#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialModes.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CClusteredLightingMaterialData;
class CDirectionalLightingMaterialData;
class CGraphicsTextureToken;

namespace NMaterialClusteredLightPrePass {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_flags_material_data_id();
EMaterialDataId get_depth_map_material_data_id();
EMaterialDataId get_gbuffer_material_data_id();
EMaterialDataId get_gbuffer_flags_material_data_id();
rstl::single_ptr< CMaterialInstanceData >
build_instance(const rstl::enum_bit_field< EFeatureFlag, int, EFeatureFlag(2) >& features,
               const rstl::ncrc_ptr< CGraphicsTextureToken >& depth,
               const rstl::ncrc_ptr< CGraphicsTextureToken >& gbuffer,
               const rstl::ncrc_ptr< CGraphicsTextureToken >& gbufferFlags,
               rstl::single_ptr< CClusteredLightingMaterialData >&& clusteredLights,
               rstl::single_ptr< CDirectionalLightingMaterialData >&& directionalLights);
rstl::single_ptr< CMaterialInstanceData >
build_partial_instance(const rstl::enum_bit_field< EFeatureFlag, int, EFeatureFlag(2) >& features,
                       const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                       const rstl::ncrc_ptr< CGraphicsTextureToken >& texture2,
                       const rstl::ncrc_ptr< CGraphicsTextureToken >& texture3);

} // namespace NMaterialClusteredLightPrePass
