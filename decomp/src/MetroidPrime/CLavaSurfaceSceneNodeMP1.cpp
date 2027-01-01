#include "MetroidPrime/CLavaSurfaceSceneNodeMP1.hpp"

#include "Kyoto/Graphics/CModelRenderUtil.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "MetroidPrime/CLavaRenderCommandsMP1.hpp"
#include "MetroidPrime/CSceneGameDataMP1.hpp"
#include "MetroidPrime/NRenderThermalVisor.hpp"

CLavaSurfaceSceneNodeMP1::CLavaSurfaceSceneNodeMP1(CScene& scene, TNodeId id,
                                                   const CLavaSurfaceSceneNodeCreateData& createData,
                                                   const rstl::ncrc_ptr< CLavaSurfaceSceneNodeData >& data)
: CLavaSurfaceSceneNode(scene, id, createData, data) {}

CLavaSurfaceSceneNodeMP1::~CLavaSurfaceSceneNodeMP1() {}

void CLavaSurfaceSceneNodeMP1::PreRenderForContextConcurrent(const CScene&, CGraphicsDeviceContext& context,
                                                             const CSceneRenderContext& renderContext,
                                                             CSceneRenderBins&) {
  if (IsMaterialReady()) {
    UpdateSurfaceDynamics(context, renderContext);
  }
}

void CLavaSurfaceSceneNodeMP1::RenderUnsortedCustomConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                              const CSceneRenderContext& renderContext,
                                                              const IRenderSceneNodeCustomData* data) const {
  if (data == nullptr) {
    return;
  }
  switch (data->GetId()) {
  case NCustomRender::kLC_Normal:
    RenderNormal(scene, context, renderContext,
                 static_cast< const NCustomRender::CNormalLavaRenderCommandMP1& >(*data));
    break;
  case NCustomRender::kLC_Thermal:
    RenderThermal(scene, context, renderContext,
                  static_cast< const NCustomRender::CThermalLavaRenderCommandMP1& >(*data));
    break;
  default:
    break;
  }
}

void CLavaSurfaceSceneNodeMP1::RenderNormal(const CScene&, CGraphicsDeviceContext& context,
                                            const CSceneRenderContext& renderContext,
                                            const NCustomRender::CNormalLavaRenderCommandMP1&) const {
  CMaterialInstance instance;
  instance.Append(renderContext.mMaterialInstance);
  CModelRenderUtil::BindOpaqueMeshState(context, kCF_Greater, kDWE_Enabled);
  RenderAllNoState(context, renderContext, instance, renderContext.mFallbackMaterialInstance);
}

void CLavaSurfaceSceneNodeMP1::RenderThermal(const CScene& scene, CGraphicsDeviceContext& context,
                                             const CSceneRenderContext& renderContext,
                                             const NCustomRender::CThermalLavaRenderCommandMP1&) const {
  CMaterialInstance instance;
  instance.Append(renderContext.mMaterialInstance);
  CMaterialInstance fallback;
  NRenderThermalVisor::SModelOverrideMtrlData overrideData;
  const CSceneGameDataMP1* const gameData =
      static_cast< const CSceneGameDataMP1* >(scene.GetSceneGameDataInterfacePtr());
  if (gameData != nullptr && gameData->mThermalData != nullptr) {
    NRenderThermalVisor::append_model_override_and_fallback_mtrl(
        instance, fallback, overrideData, 1.f, 0.f, renderContext.mTonemapParams.GetInverseExposure(kEU_Auto),
        rstl::optional_object< CVector4f >(), *gameData->mThermalData);
  }
  fallback.Append(renderContext.mFallbackMaterialInstance);
  CModelRenderUtil::BindOpaqueMeshState(context, kCF_Greater, kDWE_Enabled);
  RenderAllNoState(context, renderContext, instance, &fallback);
}
