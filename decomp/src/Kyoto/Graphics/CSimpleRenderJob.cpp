#include "Kyoto/Graphics/CSimpleRenderJob.hpp"

#include "Kyoto/Graphics/CCameraSceneNode.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/CRenderJobMsg.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CSceneRenderQuery.hpp"
#include "Kyoto/Math/CColor4f.hpp"

namespace NRenderTargets {
rstl::ncrc_ptr< CGraphicsFrameBufferToken > get_content_frame_buffer();
}

IRenderJobMsgData::~IRenderJobMsgData() {}

CSimpleRenderJob::CSimpleRenderJob() {}

CSimpleRenderJob::~CSimpleRenderJob() {}

void CSimpleRenderJob::Execute(CRenderManager&, CScene* scene) {
  CGraphicsDeviceContext& context = CGraphicsServerDevice::DefaultContext();
  const CGraphicsFrameBufferToken* const frameBuffer = context.GetBoundFrameBuffer();
  if (frameBuffer == nullptr) {
    return;
  }
  {
    CGraphicsState state;
    state.SetCullMode(kCM_Back);
    state.SetClearColor(CDrawState::GetClearColorBlack());
    state.SetDepthMode(SDepthModeState(EDepthMode(0)));
    context.BindState(state);
  }
  context.ClearTarget(CClearTargets(uchar(7)));
  const CCameraSceneNode& camera = *scene->GetDrawCamera();
  const CCameraSceneNode& cullCamera = *scene->GetCullCamera();
  context.TransformCache().BindProjectionState(camera.GetProjectionState());
  context.TransformCache().BindRetroViewToWorld(camera.GetCameraToWorld());
  CSceneRenderQuery query;
  query.SetFrustum(cullCamera.GetFrustum());
  CSceneRenderContext renderContext(*scene, cullCamera.GetCameraToWorld(), frameBuffer->GetViewport(), nullptr, query,
                                    NModelLod::BuildParamsFromCameraAndViewport(cullCamera, frameBuffer->GetViewport()),
                                    CSceneTonemapParams(), CSceneRenderContext::kRP_Color,
                                    NSceneRenderContext::TFlags());
  scene->RenderAll(context, renderContext, kMT_ForwardRender);
}

// The only one is a color to fill the picture with.
void CSimpleRenderJob::HandleMsg(CRenderManager&, const CRenderJobMsg& msg) {
  if (msg.GetMsg() != 0) {
    return;
  }
  CGraphicsDeviceContext& context = CGraphicsServerDevice::DefaultContext();
  CGraphicsFrameBufferToken* const frameBuffer = NRenderTargets::get_content_frame_buffer().get();
  if (frameBuffer != nullptr) {
    context.BindFrameBuffer(*frameBuffer);
    CGraphicsState state;
    state.SetClearColor(TRenderJobMsg1< 0, CColor4f, 1129071170 >::Get(msg));
    context.BindState(state);
    context.ClearTarget(CClearTargets(uchar(7)));
    context.UnBindFrameBuffer();
  }
}
