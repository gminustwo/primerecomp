#include "MetroidPrime/CGameRendererDefault.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Graphics/CRenderJobMsg.hpp"
#include "Kyoto/Graphics/CRenderManager.hpp"
#include "Kyoto/Graphics/CSceneProxy.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CGameAuxRenderJob.hpp"
#include "MetroidPrime/CGameDrawState.hpp"
#include "MetroidPrime/CGameGraphics.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CGameCameraFilter.hpp"
#include "MetroidPrime/Cameras/CGameCameraLetterbox.hpp"
#include "MetroidPrime/NGameAuxRenderJob.hpp"

static const CColor4f skBlack(0.f, 0.f, 0.f, 1.f);

CGameRendererDefault::CGameRendererDefault() : mGameJob(nullptr), mAuxJob(nullptr) {}

CGameRendererDefault::~CGameRendererDefault() {}

void CGameRendererDefault::Initialize() {
  {
    const rstl::ncrc_ptr< IRenderJobBuilder > builder =
        rstl::make_ncrc_ptr< CTemplatedRenderJobBuilder< CGameRenderJob > >();
    mGameJob.reset(NEW CRenderJobProxy(builder));
  }
  {
    const rstl::ncrc_ptr< IRenderJobBuilder > builder =
        rstl::make_ncrc_ptr< CTemplatedRenderJobBuilder< CGameAuxRenderJob > >();
    mAuxJob.reset(NEW CRenderJobProxy(builder));
  }
}

void CGameRendererDefault::Shutdown() {
  mGameJob.reset(nullptr);
  mAuxJob.reset(nullptr);
}

void CGameRendererDefault::SetClearScreenColor(bool clear) {
  if (mGameJob.get() != nullptr) {
    CGameRenderJob::TClearFlags flags = CGameRenderJob::skDefaultClearFlags;
    flags.Set(kCT_Color, clear);
    mGameJob->SendMsg(CGameRenderJob::MakeChangeDefaultClearFlagsMsg(flags));
  }
}

void CGameRendererDefault::SetFxaaQuality(NFXAA::EQuality quality) {
  if (mGameJob.get() != nullptr) {
    mGameJob->SendMsg(CGameRenderJob::MakeSetFxaaParamsMsg(quality));
  }
}

void CGameRendererDefault::SetZoneAndRoomGroupIds(uchar zone, uchar room) {
  if (mGameJob.get() != nullptr) {
    mGameJob->SendMsg(CGameRenderJob::MakeCurrentGroupIdMsg(zone, room));
  }
}

void CGameRendererDefault::RequestCopyPrimaryFrameBuffer() {
  if (mGameJob.get() != nullptr) {
    mGameJob->SendMsg(CGameRenderJob::MakeCopyFrameBufferMsg());
  }
}

void CGameRendererDefault::RequestDrawFrameBufferCopy(const CColor4f& color) {
  if (mGameJob.get() != nullptr) {
    mGameJob->SendMsg(CGameRenderJob::MakeDrawFrameBufferCopyMsg(color));
  }
}

void CGameRendererDefault::RenderScene(CStateManager& mgr, const CGameDrawState& state,
                                       rstl::ncrc_ptr< CSceneProxy >& scene) {
  const CSceneManager* const manager = mgr.SceneManager();
  // Nothing shows through a cover that is opaque.
  if (manager->IsCoverActive() && manager->GetCoverColor().GetAlpha() >= 1.f) {
    mAuxJob->SendMsg(NGameAuxRenderJob::build_exec_task_msg(NGameAuxRenderJob::build_clear_screen_task(skBlack)));
  } else {
    RenderSceneGroup(scene, CGameRenderJob::kRGP_Game);
  }
  if (manager->IsCoverActive()) {
    if (manager->GetCoverColor().GetAlpha() > 0.f) {
      mAuxJob->SendMsg(
          NGameAuxRenderJob::build_exec_task_msg(NGameAuxRenderJob::build_blend_screen_task(manager->GetCoverColor())));
    }
    RenderSceneGroup(scene, CGameRenderJob::kRGP_SpecialGroup);
  }
  if (gpGameGraphics->GetX10()) {
    mGameJob->SendMsg(CGameRenderJob::MakeRenderFxaaMsg());
  }
  gpGameGraphics->SetX10(true);
  mgr.DisplayManager()->CameraFilter()->Render();
  mgr.DisplayManager()->CameraLetterBox()->Render();
  if (state.GetHardwareMode() == 0) {
    mAuxJob->SendMsg(NGameAuxRenderJob::build_exec_task_msg(NGameAuxRenderJob::build_copy_content_to_main_task()));
  }
}

void CGameRendererDefault::RenderSceneGroup(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                            CGameRenderJob::ERenderGroupPass pass) {
  mGameJob->SendMsg(CGameRenderJob::MakeChangeRenderGroupPassMsg(pass));
  mGameJob->Execute(scene);
}
