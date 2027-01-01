#include "MetroidPrime/CGameAuxRenderJob.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsUtilCache.hpp"
#include "Kyoto/Graphics/CRender2D.hpp"
#include "Kyoto/Graphics/NRenderTargets.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Materials/CMaterialData.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/NMaterialSimpleColor.hpp"
#include "Kyoto/Materials/NMaterialSimpleTexture.hpp"
#include "Kyoto/Math/CAABox2i.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/reserve_by_doubling.hpp"
#include "rstl/single_ptr.hpp"

#define NEW new ("NA", nullptr)

namespace {

using NGameAuxRenderJob::ITask;

typedef TRenderJobMsg1< CGameAuxRenderJob::kM_AddTask, rstl::ncrc_ptr< ITask >, 'TASK' > TAddTaskMsg;
typedef TRenderJobMsg1< CGameAuxRenderJob::kM_ExecTask, rstl::ncrc_ptr< ITask >, 'TASK' > TExecTaskMsg;

const CColor4f skWhite(1.f, 1.f, 1.f, 1.f);

// The names of the tasks are guesses, after the functions that make them.
class CClearScreenTask : public ITask {
public:
  inline explicit CClearScreenTask(const CColor4f& color) : mColor(color) {}
  void Draw(CGraphicsDeviceContext& context) override;

private:
  CColor4f mColor;
};
CHECK_SIZEOF(CClearScreenTask, 0x18);

class CBlendScreenTask : public ITask {
public:
  inline explicit CBlendScreenTask(const CColor4f& color) : mColor(color) {}
  void Draw(CGraphicsDeviceContext& context) override;

private:
  CColor4f mColor;
};
CHECK_SIZEOF(CBlendScreenTask, 0x18);

class CColorScreenTask : public ITask {
public:
  inline CColorScreenTask(const CColor4f& color, const SBlendModeState& blend) : mColor(color), mBlend(blend) {}
  void Draw(CGraphicsDeviceContext& context) override;

private:
  CColor4f mColor;
  SBlendModeState mBlend;
};
CHECK_SIZEOF(CColorScreenTask, 0x80);

class CSplashscreenTask : public ITask {
public:
  inline CSplashscreenTask(CToken& texture, float alpha)
  : mMaterial(NMaterialSimpleTexture::build_texture_sample_mod_color_instance(
                  TCachedToken< CGraphicsTextureToken >(texture), skWhite)
                  .release())
  , mAlpha(alpha) {}
  void Draw(CGraphicsDeviceContext& context) override;

private:
  rstl::auto_ptr< CMaterialInstanceData > mMaterial;
  float mAlpha;
};
CHECK_SIZEOF(CSplashscreenTask, 0x20);

class CTickerTask : public ITask {
public:
  inline explicit CTickerTask(CToken& texture)
  : mMaterial(NMaterialSimpleTexture::build_texture_sample_instance(TCachedToken< CGraphicsTextureToken >(texture))) {}
  void Draw(CGraphicsDeviceContext& context) override;

private:
  rstl::single_ptr< CMaterialInstanceData > mMaterial;
};
CHECK_SIZEOF(CTickerTask, 0x10);

class CCopyContentToMainTask : public ITask {
public:
  void Draw(CGraphicsDeviceContext& context) override;
};

} // namespace

namespace NGameAuxRenderJob {

ITask::~ITask() {}

rstl::ncrc_ptr< ITask > build_clear_screen_task(const CColor4f& color) {
  return rstl::ncrc_ptr< ITask >(NEW CClearScreenTask(color));
}

rstl::ncrc_ptr< ITask > build_blend_screen_task(const CColor4f& color) {
  return rstl::ncrc_ptr< ITask >(NEW CBlendScreenTask(color));
}

rstl::ncrc_ptr< ITask > build_color_screen_task(const CColor4f& color, const SBlendModeState& blend) {
  return rstl::ncrc_ptr< ITask >(NEW CColorScreenTask(color, blend));
}

rstl::ncrc_ptr< ITask > build_splashscreen_task(CToken& texture, float alpha) {
  return rstl::ncrc_ptr< ITask >(NEW CSplashscreenTask(texture, alpha));
}

rstl::ncrc_ptr< ITask > build_ticker_task(CToken& texture) {
  return rstl::ncrc_ptr< ITask >(NEW CTickerTask(texture));
}

rstl::ncrc_ptr< ITask > build_copy_content_to_main_task() {
  return rstl::ncrc_ptr< ITask >(NEW CCopyContentToMainTask());
}

CRenderJobMsg build_clear_tasks_msg() {
  return CRenderJobMsg(CGameAuxRenderJob::kM_ClearTasks, rstl::rc_ptr< IRenderJobMsgData >());
}

CRenderJobMsg build_add_task_msg(const rstl::ncrc_ptr< ITask >& task) { return TAddTaskMsg::Build(task); }

CRenderJobMsg build_exec_task_msg(const rstl::ncrc_ptr< ITask >& task) { return TExecTaskMsg::Build(task); }

} // namespace NGameAuxRenderJob

CGameAuxRenderJob::CGameAuxRenderJob() {}

CGameAuxRenderJob::~CGameAuxRenderJob() {}

void CGameAuxRenderJob::Execute(CRenderManager&, CScene*) {
  CGraphicsDeviceContext& context = CGraphicsServerDevice::DefaultContext();
  context.BindFrameBuffer(*NRenderTargets::get_main_frame_buffer());
  for (const rstl::ncrc_ptr< ITask >& task : mTasks) {
    task->Draw(context);
  }
  context.UnBindFrameBuffer();
}

void CGameAuxRenderJob::HandleMsg(CRenderManager&, const CRenderJobMsg& msg) {
  switch (msg.GetMsg()) {
  case kM_ClearTasks:
    mTasks.clear();
    break;
  case kM_AddTask:
    rstl::reserve_by_doubling(mTasks, ulong(long(mTasks.size()) + 1), 1);
    mTasks.push_back(TAddTaskMsg::Get(msg));
    break;
  case kM_ExecTask: {
    CGraphicsDeviceContext& context = CGraphicsServerDevice::DefaultContext();
    if (ITask* const task = TExecTaskMsg::Get(msg).get()) {
      task->Draw(context);
    }
    break;
  }
  }
}

namespace {

void CClearScreenTask::Draw(CGraphicsDeviceContext& context) {
  CGraphicsState state;
  state.SetClearColor(mColor);
  context.BindState(state);
  context.ClearTarget(CClearTargets(uchar(7)));
}

void CBlendScreenTask::Draw(CGraphicsDeviceContext& context) {
  CRender2D::SetupTransforms(context.TransformCache());
  context.BindFrameBuffer(*NRenderTargets::get_main_frame_buffer());
  CGraphicsState state;
  state.SetBlendMode(SBlendModeState(kBM_Alpha));
  state.SetDepthMode(SDepthModeState(kDM_Always));
  context.BindState(state);
  const rstl::single_ptr< CMaterialInstanceData > material = NMaterialSimpleColor::build_color_sample_instance(mColor);
  CGraphicsUtilCache::Get()->DrawUniformQuad_PositionOnly(context, *material);
}

void CColorScreenTask::Draw(CGraphicsDeviceContext& context) {
  CRender2D::SetupTransforms(context.TransformCache());
  CGraphicsState state;
  state.SetBlendMode(mBlend);
  state.SetDepthMode(SDepthModeState(kDM_Always));
  context.BindState(state);
  const rstl::single_ptr< CMaterialInstanceData > material = NMaterialSimpleColor::build_color_sample_instance(mColor);
  CGraphicsUtilCache::Get()->DrawUniformQuad_PositionOnly(context, *material);
}

void CSplashscreenTask::Draw(CGraphicsDeviceContext& context) {
  if (mMaterial.get() == nullptr || !mMaterial->IsReady()) {
    return;
  }
  CGraphicsFrameBufferToken* const frameBuffer = NRenderTargets::get_main_frame_buffer().get();
  if (frameBuffer == nullptr) {
    return;
  }
  CRender2D::SetupTransforms(context.TransformCache());
  context.BindFrameBuffer(*frameBuffer);
  CRender2D::BindState(context, kBM_Alpha);
  mMaterial->BindColorData(NMaterialSimpleTexture::get_color_sample_data_id(), CColor4f(1.f, 1.f, 1.f, mAlpha));
  CGraphicsUtilCache::Get()->DrawUniformQuad_PositionTexCoordOnly(context, *mMaterial);
  context.UnBindFrameBuffer();
}

// In a corner of the screen, as large as it would be on one of 1280 by 720.
void CTickerTask::Draw(CGraphicsDeviceContext& context) {
  if (mMaterial.get() == nullptr || !mMaterial->IsReady()) {
    return;
  }
  const CMaterialTextureData* const data =
      mMaterial->GetTextureData(NMaterialSimpleTexture::get_texture_sample_data_id());
  if (data == nullptr) {
    return;
  }
  const CGraphicsTextureToken* const texture = data->GetTexture();
  if (texture == nullptr) {
    return;
  }
  const uint width = texture->GetWidth();
  const uint height = texture->GetHeight();
  const CAABox2i bounds = CGraphicsServerDevice::GetCurrentContextBounds();
  const float scaleX = float(bounds.GetWidth()) / 1280.f;
  const float scaleY = float(bounds.GetHeight()) / 720.f;
  context.SetViewport(int(uint(scaleX * 64.f)), int(uint(scaleY * 64.f)), int(uint(scaleX * float(width))),
                      int(uint(scaleY * float(height))));
  CGraphicsUtilCache::Get()->DrawUniformQuad_PositionTexCoordOnly(context, *mMaterial);
}

void CCopyContentToMainTask::Draw(CGraphicsDeviceContext& context) {
  const rstl::ncrc_ptr< CGraphicsFrameBufferToken > content = NRenderTargets::get_content_frame_buffer();
  const rstl::ncrc_ptr< CGraphicsFrameBufferToken > main = NRenderTargets::get_main_frame_buffer();
  if (content.get() != nullptr && main.get() != nullptr && content.get() != main.get()) {
    const rstl::single_ptr< CMaterialInstanceData > material =
        NMaterialSimpleTexture::build_texture_sample_untransformed_instance(content->GetColorAttachment(0));
    CRender2D::BindState(context, kBM_Opaque);
    CRender2D::DrawFullTarget_Untransformed(context, *main, *material);
  }
}

} // namespace
