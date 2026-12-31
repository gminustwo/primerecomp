#include "Kyoto/Graphics/NVertexBlend.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"

const uint NVertexBlend::skInvalidBlendDataHandle = uint(-1);
const ushort NVertexBlend::skVertexBlendTextureSlices = 128;
const uint NVertexBlend::skVertexBlendTextureDim = 512;
const int NVertexBlend::skInvalidObjectStoreId = -1;
const uint NVertexBlend::skVertexBlendTextureSize =
    skVertexBlendTextureDim * skVertexBlendTextureDim * NTextureFormat::get_bytes_per_block(ETextureFormat(2));

uint NVertexBlend::make_material_paint_handle(ushort start, ushort end) { return start | uint(end) << 16; }

ushort NVertexBlend::get_start_slice_index_from_handle(uint handle) { return ushort(handle); }

ushort NVertexBlend::get_end_slice_index_from_handle(uint handle) { return ushort(handle >> 16); }

ushort NVertexBlend::get_slice_count_from_handle(uint handle) { return ushort((handle >> 16) - handle); }

bool NVertexBlend::palette_is_valid(const rstl::reserved_vector< rstl::ncrc_ptr< CGraphicsTextureToken >, 3 >& palette) {
  return palette[0].get() != nullptr && palette[1].get() != nullptr && palette[2].get() != nullptr;
}

EMaterialDataId NVertexBlend::get_vertex_paint_mesh_data_id() { return kMDI_TCH0; }

EMaterialDataId NVertexBlend::get_vertex_paint_diffuse_palette_id() { return kMDI_TCH3; }

EMaterialDataId NVertexBlend::get_vertex_paint_normal_palette_id() { return kMDI_TCH2; }

EMaterialDataId NVertexBlend::get_vertex_paint_specular_palette_id() { return kMDI_TCH4; }
