#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsDeviceContext;
class CGraphicsFrameBufferToken;
class CGraphicsTextureToken;

// Shows how much work each pixel's shader is, by colors.
namespace NMaterialShaderComplexity {
// The values' names are guesses.
enum ELUT : int { kLUT_BlueToGreen, kLUT_Heat, kLUT_Gray, kLUT_Count };
enum EType : int { kT_Game, kT_Fixed };

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_params_id();
EMaterialDataId get_complexity_texture_id();
EMaterialDataId get_remap_texture_id();

rstl::single_ptr< CMaterialInstanceData > build_instance(ELUT colors);
// How many instructions and texture reads there are, from 0 for few to 1 for many. The first number has no weight.
float compute_complexity(EType type, int unused, int instructions, int textureReads);
void render_complexity_remap(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                             CMaterialInstanceData& material, const rstl::ncrc_ptr< CGraphicsTextureToken >& complexity);

} // namespace NMaterialShaderComplexity
