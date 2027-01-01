#pragma once

#include "Kyoto/Graphics/CSceneRenderBins.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"

class CGameCamera;
class CGameRenderCommandState;
class CGraphicsDeviceContext;
class CGraphicsFrameBufferToken;
class CMaterialInstance;
class CModelSceneNodeProxyMP1;
class CScene;
class CSceneRenderContext;
class CSkinnedModelSceneNodeProxyMP1;
class CVector3f;
struct SGameCommandXRayState;

namespace NBakedLighting {
class CBakedLightingFrameDataCache;
}

// The picture through the X-Ray Visor.
namespace NRenderXRayVisor {
enum EXRayPass {}; // goes to the shader as a number

// What it is drawn with, for whoever keeps it.
class IData {
public:
  virtual ~IData() {}
};

rstl::single_ptr< NRenderXRayVisor::IData > create_render_data();
// Gives what the scene is to be drawn in.
rstl::ncrc_ptr< CGraphicsFrameBufferToken > init_frame(const rstl::ncrc_ptr< CGraphicsFrameBufferToken >& target,
                                                       const SGameCommandXRayState& state,
                                                       NBakedLighting::CBakedLightingFrameDataCache& bakedLighting,
                                                       IData& data);
void init_render_context(CSceneRenderContext& renderContext, const IData& data);
void accumulate_xray_from_scene_nodes(const CScene& scene, float& backgroundGamma, float& depthHigh, float& depthLow,
                                      float& shadowMod);
void render_xray_effect(const CScene& scene, NBakedLighting::CBakedLightingFrameDataCache& bakedLighting,
                        CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext, IData& data,
                        EXRayPass pass);
void xray_blend_upscale(CGraphicsDeviceContext& context, IData& data);
bool load_xray_material_state(CMaterialInstance& instance); // whether it could
void end_frame(NBakedLighting::CBakedLightingFrameDataCache& bakedLighting);

float get_distance_faded_xray_opacity(const CVector3f& position, const CVector3f& camera, float fadeStart,
                                      float fadeEnd);
void queue_model_render_xray_distance_faded(CModelSceneNodeProxyMP1& proxy, CGameRenderCommandState& state,
                                            const CColor4f& color, const CGameCamera& camera, float fadeStart,
                                            float fadeEnd);
void queue_skinned_model_render_xray_distance_faded(CSkinnedModelSceneNodeProxyMP1& proxy,
                                                    CGameRenderCommandState& state, const CColor4f& color,
                                                    const CGameCamera& camera, float fadeStart, float fadeEnd);
} // namespace NRenderXRayVisor
