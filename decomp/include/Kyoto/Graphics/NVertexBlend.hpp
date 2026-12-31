#pragma once

#include "Kyoto/Materials/MaterialTypes.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CGraphicsTextureToken;

// Paint on the vertices of models: which of a palette's materials shows how much. All paint is in the layers ("slices")
// of one texture; a handle says which are whose.
namespace NVertexBlend {
// Where a palette's textures come from. The name of the value is a guess.
enum EPaletteResourceType : int { kPRT_ObjectStore };

extern const uint skInvalidBlendDataHandle;
extern const ushort skVertexBlendTextureSlices;
extern const uint skVertexBlendTextureDim;
extern const int skInvalidObjectStoreId;
extern const uint skVertexBlendTextureSize; // of a slice

uint make_material_paint_handle(ushort start, ushort end);
ushort get_start_slice_index_from_handle(uint handle);
ushort get_end_slice_index_from_handle(uint handle);
ushort get_slice_count_from_handle(uint handle);
bool palette_is_valid(const rstl::reserved_vector< rstl::ncrc_ptr< CGraphicsTextureToken >, 3 >& palette);
EMaterialDataId get_vertex_paint_mesh_data_id();
EMaterialDataId get_vertex_paint_diffuse_palette_id();
EMaterialDataId get_vertex_paint_normal_palette_id();
EMaterialDataId get_vertex_paint_specular_palette_id();
} // namespace NVertexBlend
