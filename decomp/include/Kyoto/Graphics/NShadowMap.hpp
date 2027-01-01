#pragma once

#include "Kyoto/Graphics/SScissorTestState.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAABox;
class CAABox2i;
class CAbsAngle;
class CCameraSceneNode;
class CFrustumPlanes;
class CGraphicsDeviceContext;
class CGraphicsTextureSampler;
class CGraphicsTextureToken;
class CLightGatherBin;
class CLightSceneNode;
class CRenderPass_ShadowMap_DirectionalLight;
class CRenderPass_ShadowMap_PointLight;
class CRenderPass_ShadowMap_SpotLight;
class CScene;
class CSceneRenderContext;
class CSceneRenderQueryResult;
class CShadowMaterialData;
class CSphere;
class CTransform4f;
class CVector4f;
struct SBuildTextureSamplerParams;
struct SDirectionalShadowMapData;
struct SPointShadowMapData;
struct SProjectionState;
struct SShadowMaterialData_PointLight_ShadowMap;
struct SSpotShadowMapData;

// Everything the shadow maps of the lights share.
namespace NShadowMap {
enum ETextureResolution : signed char { kTR_128, kTR_256, kTR_512, kTR_1024, kTR_2048 };
enum ECascadeCount : signed char { kCC_1, kCC_2, kCC_3, kCC_4 };

extern const SBuildTextureSamplerParams skSamplerParams;

uint get_texture_size(ETextureResolution resolution); // smaller in handheld mode
// The largest one that isn't over it, or else the smallest.
ETextureResolution find_texture_resolution(uint size);
// By how large a light is on the screen.
ETextureResolution calc_texture_resolution(float distance, float radius, const CAbsAngle& angle,
                                           ETextureResolution min, ETextureResolution max);
uint get_texture_mip_level(ETextureResolution resolution);

float get_cascade_padding();
uint get_cascade_count(ECascadeCount count);

void resolve_spot_shadow_map_data(SSpotShadowMapData& data);
void resolve_point_shadow_map_data(SPointShadowMapData& data);
void resolve_directional_shadow_map_data(SDirectionalShadowMapData& data);

CVector4f
build_point_light_shadow_proj_params(const SShadowMaterialData_PointLight_ShadowMap& data);

// The part of the viewport something covers; off when that is nothing.
SScissorTestState build_scissor_test(const CAABox2i& viewport, const SProjectionState& projection,
                                     const CTransform4f& camera, const CSphere& sphere);
SScissorTestState build_scissor_test(const CAABox2i& viewport, const SProjectionState& projection,
                                     const CTransform4f& camera, const CAABox& box);
SScissorTestState build_scissor_test(const CAABox2i& viewport, const SProjectionState& projection,
                                     const CTransform4f& camera, const CFrustumPlanes& frustum);

ulong build_texture_handle(const CGraphicsTextureToken& texture,
                           const CGraphicsTextureSampler& sampler);
void insert_barrier_for_shadow_map_generation(CGraphicsDeviceContext& context);

typedef rstl::vector< const CLightSceneNode* > TLightNodes;
typedef rstl::vector< rstl::auto_ptr< CShadowMaterialData > > TShadowData;

// One texture for the shadow maps of so many lights; null for none.
rstl::ncrc_ptr< CGraphicsTextureToken > build_spot_shared_shadow_map_texture(CGraphicsDeviceContext& context,
                                                                             uint count);
rstl::ncrc_ptr< CGraphicsTextureToken > build_point_shared_shadow_map_texture(CGraphicsDeviceContext& context,
                                                                              uint count);
rstl::ncrc_ptr< CGraphicsTextureToken >
build_directional_shared_shadow_map_texture(CGraphicsDeviceContext& context,
                                            rstl::memory_array< const CLightSceneNode* const > lights);

// Draws the shadow maps. The lights that get none are put with those that throw no shadows.
void accumulate_spot_light_shadow_maps(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                                       CScene& scene, const CCameraSceneNode& camera, CLightGatherBin& lights,
                                       const CSceneRenderQueryResult& casters,
                                       const CRenderPass_ShadowMap_SpotLight& pass, TLightNodes& nodes,
                                       TShadowData& shadows);
void accumulate_point_light_shadow_maps(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                                        CScene& scene, const CCameraSceneNode& camera, CLightGatherBin& lights,
                                        const CSceneRenderQueryResult& casters,
                                        const CRenderPass_ShadowMap_PointLight& pass, TLightNodes& nodes,
                                        TShadowData& shadows);
void accumulate_directional_light_shadow_maps(CGraphicsDeviceContext& context, CScene& scene,
                                              CSceneRenderContext& renderContext, const CCameraSceneNode& camera,
                                              CLightGatherBin& lights, const CSceneRenderQueryResult& casters,
                                              const CRenderPass_ShadowMap_DirectionalLight& pass, TLightNodes& nodes,
                                              TShadowData& shadows);
void accumulate_shadow_map_lights(CGraphicsDeviceContext& context, CScene& scene, CSceneRenderContext& renderContext,
                                  const CCameraSceneNode& camera, CLightGatherBin& lights,
                                  const CSceneRenderQueryResult& casters,
                                  const CRenderPass_ShadowMap_SpotLight& spotPass,
                                  const CRenderPass_ShadowMap_PointLight& pointPass,
                                  const CRenderPass_ShadowMap_DirectionalLight& directionalPass, TLightNodes& nodes,
                                  TShadowData& shadows);
} // namespace NShadowMap
