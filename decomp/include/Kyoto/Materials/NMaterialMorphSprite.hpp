#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialModes.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsTextureToken;

class CMaterialInstanceDataBuilder;

namespace NMaterialMorphSprite {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_texture_sample_data_id();
EMaterialDataId get_lerp_value_data_id();
EMaterialDataId get_uv_params_data_id();
EMaterialDataId get_model_color_data_id();
rstl::single_ptr< CMaterialInstanceData > build_transformed_instance();
rstl::single_ptr< CMaterialInstanceData > build_untransformed_instance();
rstl::single_ptr< CMaterialInstanceData >
build_texture_sample_instance(const TCachedToken< CGraphicsTextureToken >& texture);
rstl::single_ptr< CMaterialInstanceData >
build_zoom_texture_sample_instance(const rstl::ncrc_ptr< CGraphicsTextureToken >& texture);
rstl::single_ptr< CMaterialInstanceData >
build_texture_sample_untransformed_instance(const TCachedToken< CGraphicsTextureToken >& texture);

} // namespace NMaterialMorphSprite

// Says which shader the material is to have.
CMaterialInstanceDataBuilder& add_explicit_shader_id_mtrl_data(CMaterialInstanceDataBuilder& builder,
                                                               NMaterialMorphSprite::EMorphSpriteShaderMode mode);
