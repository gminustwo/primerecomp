#pragma once

#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/NRenderUtil.hpp"
#include "Kyoto/Materials/CMaterialInstanceData_Single.hpp"
#include "Kyoto/Materials/CReflectionProbeMaterialData.hpp"
#include "Kyoto/Materials/TMaterialInstanceData_TypedSingle.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CBakedLightingManager;
class CGraphicsFrameBufferToken;
class CGraphicsTextureToken;
class CReflectionProbeManager;
class CScene;
class CSceneRenderContext;
class CVector3f;
enum ETextureFormat : int;
struct STextureViewMipLevelRange;

// What shiny things show of their surroundings: textures of a cube, blurred more in each smaller size.
namespace NReflectionProbeUtil {

// Has everything drawn show a place's surroundings, for as long as it lives. The names of the fields are guesses.
struct SReflectionProbeOverride {
  rstl::optional_object< CMaterialInstanceData_Single > mCubeMap;
  rstl::optional_object< TMaterialInstanceData_TypedSingle< CReflectionProbeMaterialData > > mParams;
  rstl::optional_object< NRenderUtil::CScopedContextOverride > mOverride;
};
CHECK_SIZEOF(SReflectionProbeOverride, 0x2ac);

// Draws the scene from its camera in the frame buffer; the third and the fourth parameter are the same one.
typedef TFunctorR< void, CScene&, CGraphicsDeviceContext&, const rstl::ncrc_ptr< CGraphicsFrameBufferToken >&,
                   const rstl::ncrc_ptr< CGraphicsFrameBufferToken >&,
                   const rstl::enum_bit_field< EClearTarget, uchar, kCT_Count > >
    TRenderScene;

bool is_capturing();
void resolve(SReflectionProbeOverride& override, CReflectionProbeManager& manager, CGraphicsDeviceContext& context,
             CSceneRenderContext& renderContext, const CVector3f& position);

// All of these are null when the graphics card has no room.
rstl::ncrc_ptr< CGraphicsTextureToken >
build_reflection_probe_cube_texture(CScene& scene, CGraphicsDeviceContext& context,
                                    rstl::enum_bit_field< EClearTarget, uchar, kCT_Count > clearTargets,
                                    const CVector3f& position, float near, float far, uint size, ETextureFormat format,
                                    uint sampleCount, TRenderScene render);
// The same surroundings on a flat rectangle, as on a map of the world.
rstl::ncrc_ptr< CGraphicsTextureToken >
build_reflection_probe_equirectangular_texture(CGraphicsDeviceContext& context,
                                               const rstl::ncrc_ptr< CGraphicsTextureToken >& cubeMap);
rstl::ncrc_ptr< CGraphicsTextureToken >
build_reflection_probe_equirectangular_texture(CGraphicsDeviceContext& context,
                                               const rstl::ncrc_ptr< CGraphicsTextureToken >& cubeMap,
                                               const STextureViewMipLevelRange& mipLevels);
rstl::ncrc_ptr< CGraphicsTextureToken >
build_reflection_probe_equirectangular_texture(CGraphicsDeviceContext& context,
                                               const rstl::ncrc_ptr< CGraphicsTextureToken >& cubeMap, uchar mipLevel);
// Divides the texture by the baked light at the place, which goes into intensity. False when that can't be done.
bool build_normalized_reflection_probe(CGraphicsDeviceContext& context,
                                       const rstl::ncrc_ptr< CGraphicsTextureToken >& cubeMap,
                                       const CBakedLightingManager* lighting, uchar group, const CVector3f& position,
                                       rstl::ncrc_ptr< CGraphicsTextureToken >& normalized, float& intensity);

} // namespace NReflectionProbeUtil
