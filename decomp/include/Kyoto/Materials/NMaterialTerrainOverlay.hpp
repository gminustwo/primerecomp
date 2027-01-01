#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

namespace NMaterialTerrainOverlay {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_overlay_color_id();
EMaterialDataId get_overlay_params_id();
EMaterialDataId get_render_wire_frame();
EMaterialDataId get_render_splat_highlight();

} // namespace NMaterialTerrainOverlay
