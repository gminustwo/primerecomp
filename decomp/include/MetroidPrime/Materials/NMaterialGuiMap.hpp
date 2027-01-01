#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CColor4f;
class CGraphicsTextureToken;

namespace NMaterialGuiMap {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_texture_sample_data_id();
EMaterialDataId get_color_blind_texture_data_id();
EMaterialDataId get_scalar_params_data_id();
EMaterialDataId get_color_data_id();
EMaterialDataId get_sprite_position_data_id();
EMaterialDataId get_map_refresh_data_id();
EMaterialDataId get_map_cell_refresh_data_id();
EMaterialDataId get_map_energy_divergence_data_id();
rstl::single_ptr< CMaterialInstanceData > build_color_instance(const CColor4f& color);
rstl::single_ptr< CMaterialInstanceData > build_lit_color_instance(const CColor4f& color);
rstl::single_ptr< CMaterialInstanceData > build_map_instance(const CColor4f& color);
rstl::single_ptr< CMaterialInstanceData > build_map_color_blind_instance(const CColor4f& color);
rstl::single_ptr< CMaterialInstanceData > build_doors_instance(const CColor4f& color);
rstl::single_ptr< CMaterialInstanceData >
build_icons_instance(const TCachedToken< CGraphicsTextureToken >& texture);
rstl::single_ptr< CMaterialInstanceData > build_basis_instance(const CColor4f& color);
rstl::single_ptr< CMaterialInstanceData > build_world_hex_surface_instance();
rstl::single_ptr< CMaterialInstanceData > build_world_hex_outline_instance();
rstl::single_ptr< CMaterialInstanceData >
build_textured_untransformed_instance(const TCachedToken< CGraphicsTextureToken >& texture,
                                      const CColor4f& color);
rstl::single_ptr< CMaterialInstanceData > build_clear_color_and_depth_instance();

} // namespace NMaterialGuiMap
