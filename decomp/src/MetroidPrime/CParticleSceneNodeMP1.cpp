#include "MetroidPrime/CParticleSceneNodeMP1.hpp"

#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp" // has the depth ranges
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CSceneRenderSort.hpp"
#include "MetroidPrime/CParticleRenderCommandsMP1.hpp"
#include "MetroidPrime/NParticleRenderUtilMP1.hpp"

CParticleSceneNodeMP1::CParticleSceneNodeMP1(CScene& scene, TNodeId id, const CParticleSceneNodeCreateData& createData,
               const rstl::ncrc_ptr< CParticleSceneNodeData >& data)
: CParticleSceneNode(scene, id, createData, data) {}

CParticleSceneNodeMP1::~CParticleSceneNodeMP1() {}

void CParticleSceneNodeMP1::PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                           const CSceneRenderContext& renderContext, CSceneRenderBins& bins) {
  if (!mPreRendered) {
    mPreRendered = true;
    PreRenderDataForFirstVisible(scene);
  }
  PreRenderDataForContext(scene, context, renderContext, bins);
}

void CParticleSceneNodeMP1::RenderUnsortedCustom(const CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                       const IRenderSceneNodeCustomData* data) const {
  if (data == nullptr || (renderContext.mTechnique == kMT_ThermalMP1 && data->GetId() != NCustomRender::kPC_Thermal)) {
    return;
  }
  switch (data->GetId()) {
  case NCustomRender::kPC_Normal:
    RenderUnsortedNormal(scene, context, renderContext,
                  static_cast< const NCustomRender::CNormalParticleRenderCommandMP1& >(*data));
    break;
  case NCustomRender::kPC_Thermal:
    RenderUnsortedThermal(scene, context, renderContext,
                  static_cast< const NCustomRender::CThermalParticleRenderCommandMP1& >(*data));
    break;
  default:
    break;
  }
}

void CParticleSceneNodeMP1::RenderUnsortedNormal(const CScene&, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                 const NCustomRender::CNormalParticleRenderCommandMP1& command) const {
  rstl::optional_object< CScopedDepthRangeResetter > range;
  NCustomRender::construct_depth_range_from_flags(context, range, command.mFlags);
  CParticleDrawParams params;
  set_draw_params_from_flags(params, command.mFlags);
  Render(NParticleSceneNode::kRP_Unsorted, context, renderContext, params);
}

void CParticleSceneNodeMP1::RenderUnsortedThermal(const CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                 const NCustomRender::CThermalParticleRenderCommandMP1& command) const {
  rstl::optional_object< CScopedDepthRangeResetter > range;
  NCustomRender::construct_depth_range_from_flags(context, range, command.mFlags);
  CParticleDrawParams params;
  set_draw_params_from_flags(params, command.mFlags);
  const CMaterialInstance* previous = renderContext.mMaterialInstance;
  CMaterialInstance instance(*previous);
  NRenderThermalVisor::SVFXOverrideMtrlData data;
  append_thermal_material(instance, data, scene, renderContext, command.mHeat);
  renderContext.mMaterialInstance = &instance;
  Render(NParticleSceneNode::kRP_Unsorted, context, renderContext, params);
  renderContext.mMaterialInstance = previous;
}

void CParticleSceneNodeMP1::RenderDepthSortedCustom(const CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                       const IRenderSceneNodeCustomData* data) const {
  if (data == nullptr || (renderContext.mTechnique == kMT_ThermalMP1 && data->GetId() != NCustomRender::kPC_Thermal)) {
    return;
  }
  switch (data->GetId()) {
  case NCustomRender::kPC_Normal:
    RenderSortedNormal(scene, context, renderContext,
                  static_cast< const NCustomRender::CNormalParticleRenderCommandMP1& >(*data));
    break;
  case NCustomRender::kPC_Thermal:
    RenderSortedThermal(scene, context, renderContext,
                  static_cast< const NCustomRender::CThermalParticleRenderCommandMP1& >(*data));
    break;
  case NCustomRender::kPC_HUD:
    RenderSortedHUD(scene, context, renderContext,
                    static_cast< const NCustomRender::CHUDParticleRenderCommandMP1& >(*data));
    break;
  default:
    break;
  }
}

void CParticleSceneNodeMP1::RenderSortedNormal(const CScene&, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                 const NCustomRender::CNormalParticleRenderCommandMP1& command) const {
  rstl::optional_object< CScopedDepthRangeResetter > range;
  NCustomRender::construct_depth_range_from_flags(context, range, command.mFlags);
  CParticleDrawParams params;
  set_draw_params_from_flags(params, command.mFlags);
  Render(NParticleSceneNode::kRP_Sorted, context, renderContext, params);
}

void CParticleSceneNodeMP1::RenderSortedThermal(const CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                 const NCustomRender::CThermalParticleRenderCommandMP1& command) const {
  rstl::optional_object< CScopedDepthRangeResetter > range;
  NCustomRender::construct_depth_range_from_flags(context, range, command.mFlags);
  CParticleDrawParams params;
  set_draw_params_from_flags(params, command.mFlags);
  const CMaterialInstance* previous = renderContext.mMaterialInstance;
  CMaterialInstance instance(*previous);
  NRenderThermalVisor::SVFXOverrideMtrlData data;
  append_thermal_material(instance, data, scene, renderContext, command.mHeat);
  renderContext.mMaterialInstance = &instance;
  Render(NParticleSceneNode::kRP_Sorted, context, renderContext, params);
  renderContext.mMaterialInstance = previous;
}

void CParticleSceneNodeMP1::RenderSortedHUD(const CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                 const NCustomRender::CHUDParticleRenderCommandMP1& command) const {
  const SSceneRenderSortEntry entry(this, GetBounds());
  rstl::optional_object< CScopedDepthRangeResetter > range;
  NCustomRender::construct_depth_range_from_flags(context, range, command.mFlags);
  RenderDepthSortedEntry(scene, context, renderContext, entry);
}
