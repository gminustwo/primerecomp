#include "MetroidPrime/CGameUIRenderJob.hpp"

#include "Kyoto/Graphics/CCameraSceneNode.hpp"
#include "Kyoto/Graphics/CDrawState.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp" // for the checker: what the console's context has
#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/CGraphicsTransformCache.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CSceneRenderQuery.hpp"
#include "Kyoto/Graphics/CSceneTonemapParams.hpp"
#include "Kyoto/Graphics/NModelLod.hpp"
#include "Kyoto/Graphics/NRenderDebugDefaults.hpp"
#include "Kyoto/Graphics/NRenderTargets.hpp"
#include "Kyoto/Graphics/NRenderUtil.hpp"
#include "Kyoto/Materials/CMaterialColorData.hpp"
#include "Kyoto/Materials/TMaterialInstanceData_TypedSingle.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp"

typedef TMaterialInstanceData_TypedSingle< CMaterialColorData > TColorMaterial;

static const ushort skMapNodes = 19; // the maps' context nodes

CGameUIRenderJob::CGameUIRenderJob() {}

CGameUIRenderJob::~CGameUIRenderJob() {}

void CGameUIRenderJob::Execute(CRenderManager&, CScene* scene) {
  if (scene != nullptr) {
    RenderPrimaryPass(CGraphicsServerDevice::DefaultContext(), *scene);
  }
}

void CGameUIRenderJob::HandleMsg(CRenderManager&, const CRenderJobMsg&) {}

void CGameUIRenderJob::BindCameraTransforms(CGraphicsDeviceContext& context, const CCameraSceneNode& camera) {
  context.TransformCache().BindProjectionState(camera.GetProjectionState());
  context.TransformCache().BindRetroViewToWorld(camera.GetCameraToWorld());
}

void CGameUIRenderJob::RenderPrimaryPass(CGraphicsDeviceContext& context, CScene& scene) {
  if (!scene.RenderListHasEntries(0) && scene.FirstActiveContextNodeByListId(skMapNodes) == nullptr) {
    return;
  }
  const CCameraSceneNode& cullCamera = *scene.GetCullCamera();
  const CCameraSceneNode& drawCamera = *scene.GetDrawCamera();
  BindCameraTransforms(context, drawCamera);
  context.BindDefaultState();
  const rstl::ncrc_ptr< CGraphicsFrameBufferToken > target = NRenderTargets::get_main_frame_buffer();
  const CSceneRenderQuery query(cullCamera.GetFrustum());
  CSceneRenderContext renderContext(scene, cullCamera.GetCameraToWorld(), target->GetViewport(), nullptr, query,
                                    NModelLod::BuildParamsFromCameraAndContext(cullCamera), CSceneTonemapParams(),
                                    CSceneRenderContext::kRP_Color, NSceneRenderContext::TFlags());
  const TColorMaterial backlight(
      skUnknownMaterialId, TMaterialFlags(), kMDI_BKGL,
      CColor4f(NRenderDebugDefaults::skBacklightBack, NRenderDebugDefaults::skBacklightTop, 0.f, 0.f));
  const NRenderUtil::CScopedContextOverride backlightOverride(renderContext, &backlight,
                                                              NRenderUtil::CScopedContextOverride::kOM_Before);
  context.BindFrameBuffer(*target);
  context.ClearTarget(CClearTargets(uchar(2)));
  mMaps.RenderGame(scene, context, renderContext, skMapNodes);
  mMaps.RenderToScreen(scene, context, renderContext, CGuiMapRenderManager::kMRP_Game, skMapNodes);
  RenderZPass(context, scene, query, drawCamera);
  scene.PreRenderForContext(context, renderContext, nullptr);
  scene.RenderAll(context, renderContext, EMaterialTechnique(4));
  context.UnBindFrameBuffer();
}

void CGameUIRenderJob::RenderZPass(CGraphicsDeviceContext& context, CScene& scene, const CSceneRenderQuery& query,
                                   const CCameraSceneNode& camera) {
  if (!scene.RenderListHasEntries(2)) {
    return;
  }
  const rstl::ncrc_ptr< CGraphicsFrameBufferToken > target = NRenderTargets::get_main_frame_buffer();
  CSceneRenderContext renderContext(scene, camera.GetCameraToWorld(), target->GetViewport(), nullptr, query,
                                    NModelLod::BuildParamsFromCameraAndContext(camera), CSceneTonemapParams(),
                                    CSceneRenderContext::kRP_Color, NSceneRenderContext::TFlags());
  CGraphicsState noColor;
  noColor.SetColorMask(SColorMaskState::NoColorWrite(0xff));
  context.BindState(noColor);
  scene.PreRenderForContext(2, context, renderContext, nullptr);
  scene.RenderZPass(context, 2, renderContext);
  CGraphicsState fullColor;
  fullColor.SetColorMask(SColorMaskState::FullColorWrite(0xff));
  context.BindState(fullColor);
}
