#include "MetroidPrime/CParticleGroupSceneNodeMP1.hpp"

#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp" // has the depth ranges
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CSceneRenderSort.hpp"
#include "Kyoto/Particles/CParticleSceneNode.hpp"
#include "MetroidPrime/CParticleRenderCommandsMP1.hpp"
#include "MetroidPrime/NParticleRenderUtilMP1.hpp"

static inline CParticleSceneNode* particle_node(const CScene& scene, CRenderSceneNode::TNodeId id) {
  return static_cast< CParticleSceneNode* >(const_cast< CRenderSceneNode* >(scene.GetRenderNodeById(id)));
}

CParticleGroupSceneNodeMP1::CParticleGroupSceneNodeMP1(TNodeId id, const CParticleGroupSceneNodeCreateData& createData,
               const rstl::ncrc_ptr< CParticleGroupSceneNodeData >& data)
: CParticleGroupSceneNode(id, createData, data) {}

CParticleGroupSceneNodeMP1::~CParticleGroupSceneNodeMP1() {}

void CParticleGroupSceneNodeMP1::PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                           const CSceneRenderContext& renderContext, CSceneRenderBins& bins) {
  if (!mPreRendered) {
    mPreRendered = true;
    for (TNodeId id : mNodes) {
      if (CParticleSceneNode* node = particle_node(scene, id)) {
        node->PreRenderDataForFirstVisible(scene);
      }
    }
  }
  for (TNodeId id : mNodes) {
    if (CParticleSceneNode* node = particle_node(scene, id)) {
      node->PreRenderDataForContext(scene, context, renderContext, bins);
    }
  }
}

void CParticleGroupSceneNodeMP1::RenderUnsortedCustom(const CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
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

void CParticleGroupSceneNodeMP1::RenderUnsortedNormal(const CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                 const NCustomRender::CNormalParticleRenderCommandMP1& command) const {
  const SSceneRenderSortEntry entry(this, kSEF_Unsorted, 0.f, GetBounds());
  rstl::optional_object< CScopedDepthRangeResetter > range;
  NCustomRender::construct_depth_range_from_flags(context, range, command.mFlags);
  CParticleDrawParams params;
  set_draw_params_from_flags(params, command.mFlags);
  RenderUnsortedEntryWithParams(scene, context, renderContext, params, entry);
}

void CParticleGroupSceneNodeMP1::RenderUnsortedThermal(const CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                 const NCustomRender::CThermalParticleRenderCommandMP1& command) const {
  const SSceneRenderSortEntry entry(this, kSEF_Unsorted, 0.f, GetBounds());
  rstl::optional_object< CScopedDepthRangeResetter > range;
  NCustomRender::construct_depth_range_from_flags(context, range, command.mFlags);
  CParticleDrawParams params;
  set_draw_params_from_flags(params, command.mFlags);
  const CMaterialInstance* previous = renderContext.mMaterialInstance;
  CMaterialInstance instance(*previous);
  NRenderThermalVisor::SVFXOverrideMtrlData data;
  append_thermal_material(instance, data, scene, renderContext, command.mHeat);
  renderContext.mMaterialInstance = &instance;
  RenderUnsortedEntryWithParams(scene, context, renderContext, params, entry);
  renderContext.mMaterialInstance = previous;
}

void CParticleGroupSceneNodeMP1::RenderDepthSortedCustom(const CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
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

void CParticleGroupSceneNodeMP1::RenderSortedNormal(const CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                 const NCustomRender::CNormalParticleRenderCommandMP1& command) const {
  const SSceneRenderSortEntry entry(this, kSEF_DepthSorted, 0.f, GetBounds());
  rstl::optional_object< CScopedDepthRangeResetter > range;
  NCustomRender::construct_depth_range_from_flags(context, range, command.mFlags);
  CParticleDrawParams params;
  set_draw_params_from_flags(params, command.mFlags);
  RenderDepthSortedEntryWithParams(scene, context, renderContext, params, entry);
}

void CParticleGroupSceneNodeMP1::RenderSortedThermal(const CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                 const NCustomRender::CThermalParticleRenderCommandMP1& command) const {
  const SSceneRenderSortEntry entry(this, kSEF_DepthSorted, 0.f, GetBounds());
  rstl::optional_object< CScopedDepthRangeResetter > range;
  NCustomRender::construct_depth_range_from_flags(context, range, command.mFlags);
  CParticleDrawParams params;
  set_draw_params_from_flags(params, command.mFlags);
  const CMaterialInstance* previous = renderContext.mMaterialInstance;
  CMaterialInstance instance(*previous);
  NRenderThermalVisor::SVFXOverrideMtrlData data;
  append_thermal_material(instance, data, scene, renderContext, command.mHeat);
  renderContext.mMaterialInstance = &instance;
  RenderDepthSortedEntryWithParams(scene, context, renderContext, params, entry);
  renderContext.mMaterialInstance = previous;
}

void CParticleGroupSceneNodeMP1::RenderSortedHUD(const CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                 const NCustomRender::CHUDParticleRenderCommandMP1& command) const {
  const SSceneRenderSortEntry entry(this, kSEF_DepthSorted, 0.f, GetBounds());
  rstl::optional_object< CScopedDepthRangeResetter > range;
  NCustomRender::construct_depth_range_from_flags(context, range, command.mFlags);
  RenderDepthSortedEntry(scene, context, renderContext, entry);
}
