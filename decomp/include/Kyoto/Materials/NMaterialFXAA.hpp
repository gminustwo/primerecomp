#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialModes.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsTextureToken;
class CVector4f;

namespace NMaterialFXAA {

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_fxaa_texture_data_id();
EMaterialDataId get_fxaa_luma_texture_data_id();
EMaterialDataId get_fxaa_rcpFrame_data_id();
EMaterialDataId get_fxaa_rcpFrameOpt_data_id();
rstl::single_ptr< CMaterialInstanceData >
build_fxaa_instance(EFXAAShaderMode mode, const CVector4f& params, const CVector4f& params2,
                    const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                    const rstl::ncrc_ptr< CGraphicsTextureToken >& texture2);

} // namespace NMaterialFXAA
