#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialModes.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsTextureToken;
struct STonemapEvalParams;

namespace NMaterialTonemap {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_flags_data_id();
EMaterialDataId get_exposure_params_data_id();
EMaterialDataId get_toe_curve_params_data_id();
EMaterialDataId get_mid_line_params_data_id();
EMaterialDataId get_shoulder_curve_params_data_id();
EMaterialDataId get_heatmap_params_data_id0();
EMaterialDataId get_heatmap_params_data_id1();
EMaterialDataId get_source_texture_data_id();
EMaterialDataId get_color_grade_params_data_id();
EMaterialDataId get_color_grade_lut_data_id();
EMaterialDataId get_color_accessibility_lut_data_id();
rstl::single_ptr< CMaterialInstanceData >
build_piecewise_filmic_instance(const rstl::enum_bit_field< EFeatureFlag, int, EFeatureFlag(1) >& features,
                                const STonemapEvalParams& params,
                                const rstl::ncrc_ptr< CGraphicsTextureToken >& texture);

} // namespace NMaterialTonemap
