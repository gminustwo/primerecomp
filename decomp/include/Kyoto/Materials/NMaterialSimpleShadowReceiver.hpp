#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CMaterialTextureData;
class CProjectedSimpleShadowMaterialData;

namespace NMaterialSimpleShadowReceiver {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_simple_shadow_texture_data_id();
EMaterialDataId get_simple_shadow_projected_receiver_data_id();
rstl::single_ptr< CMaterialInstanceData > build_projected_simple_shadow_receiver_instance(
    rstl::single_ptr< CProjectedSimpleShadowMaterialData >&& shadow,
    rstl::single_ptr< CMaterialTextureData >&& texture);

} // namespace NMaterialSimpleShadowReceiver
