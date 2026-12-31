#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CMaterialScalarData;
class CMaterialTextureTokenData;
class CSimpleShadowMaterialData;

namespace NMaterialSimpleShadow {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_simple_shadow_texture_data_id();
EMaterialDataId get_simple_shadow_opacity_data_id();
EMaterialDataId get_simple_shadow_bounds_data_id();
rstl::single_ptr< CMaterialInstanceData >
build_simple_shadow_instance(rstl::single_ptr< CMaterialTextureTokenData >&& texture,
                             rstl::single_ptr< CMaterialScalarData >&& opacity,
                             rstl::single_ptr< CSimpleShadowMaterialData >&& bounds);

} // namespace NMaterialSimpleShadow
