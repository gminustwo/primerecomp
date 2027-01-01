#include "MetroidPrime/CHUDIOWin.hpp"

#include "Kyoto/Graphics/CRenderJobProxy.hpp"
#include "Kyoto/Graphics/CSimpleGeomSceneNodeProxy.hpp"
#include "MetroidPrime/CArchitectureMessage.hpp"
#include "MetroidPrime/CCinematicSkipIOWin.hpp"
#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CHUDRenderJob.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NIOWinStateManagerUtils.hpp"

static CHUDIOWin* sInstance;

static const int skScreenShotTarget = 1000;

CHUDIOWin::CHUDIOWin(const rstl::ncrc_ptr< CGameStateManager >& gameState, const rstl::strong_ptr< CStateManager >& mgr,
                     EMessageResult defaultResult)
: CInterfaceIOWin(rstl::string_l("HUD"), gameState, mgr, defaultResult)
, mScreenShotJob(NEW CRenderJobProxy(rstl::make_ncrc_ptr< CTemplatedRenderJobBuilder< CHUDRenderJob > >()))
, mScreenShotState(kSSS_None)
, mFramesToWait(0)
, x80_(false) {
  sInstance = this;
}

CHUDIOWin::~CHUDIOWin() { sInstance = nullptr; }

CHUDIOWin* CHUDIOWin::Instance() { return sInstance; }

bool CHUDIOWin::RequiresDraw(const CGameDrawState&) const {
  return !mStateManager->GetGameInstanceState()->GetHUDState().IsSuppressed();
}

void CHUDIOWin::Draw(const CGameDrawState& state, const CIOWinUtils& utils) const {
  CStateManager& mgr = *mStateManager;
  switch (mScreenShotState) {
  case kSSS_Capture:
    NHUDRenderJob::add_task(*mScreenShotJob,
                            NHUDRenderJob::make_screenshot_to_target_task(skScreenShotTarget, mScreenShotGeometry));
    mScreenShotJob->Execute(rstl::ncrc_ptr< CSceneProxy >());
    break;
  case kSSS_Release:
    NHUDRenderJob::add_task(*mScreenShotJob, NHUDRenderJob::make_remove_target_task(skScreenShotTarget));
    mScreenShotJob->Execute(rstl::ncrc_ptr< CSceneProxy >());
    break;
  default:
    break;
  }
  if (x80_) {
    CUISceneManager& scenes = static_cast< CUISceneManager& >(*mgr.SceneManager());
    rstl::ncrc_ptr< CSceneProxy >& perspective = scenes.PerspectiveScene();
    SetupClearFlags();
    NIOWinStateManagerUtils::PushMainRenderPass(mgr, state, perspective);
    mgr.PushRenderState(scenes.OrthographicScene(), CStateManager::kRET_Yes);
    mRenderJob->Execute(scenes.GetOrthographicScene());
  } else {
    CInterfaceIOWin::Draw(state, utils);
  }
}

CIOWin::EMessageResult CHUDIOWin::FrameBegin(CArchitectureQueue& queue) {
  CStateManager& mgr = *mStateManager;
  NGameInstanceState::CHUDState& hud = mgr.GameInstanceState()->HUDState(mgr);
  if (mScreenShotState == kSSS_None) {
    rstl::ncrc_ptr< CSimpleGeomSceneNodeCreateData > geometry;
    if (hud.ConsumePreUIScreenShotRequest(mgr, geometry)) {
      RequestToCapturePreUIScreenShot(geometry);
    }
  } else if (hud.ConsumeScreenShotReleaseRequest(mgr)) {
    RequestToReleasePreUIScreenShot();
  }
  hud.SetIsScreenShotReady(mgr, mScreenShotState == kSSS_Ready);
  hud.SetIsScreenShotError(mgr, mScreenShotState == kSSS_Error);
  hud.SetIsScreenShotWaiting(mgr, WaitingForRequestComplete());

  NGameInstanceState::CGraphicalTransitionRequests& transitions = mgr.GameInstanceState()->TransitionRequests();
  if (CCinematicSkipIOWin* const skip = CCinematicSkipIOWin::Instance()) {
    if (transitions.ConsumeDestroyCinematicSkip(mgr)) {
      skip->Leave();
    }
  } else if (transitions.ConsumeCreateCinematicSkip(mgr)) {
    rstl::ncrc_ptr< CIOWin > win(rstl::make_ncrc_ptr< CCinematicSkipIOWin >(true));
    queue.Push(NArchMsg::CreateMsg_CreateIOWin(IOWinPriorities::EIOWinMsgPriority(10),
                                               IOWinPriorities::EIOWinDrawPriority(14), win));
  } else {
    transitions.ConsumeDestroyCinematicSkip(mgr);
  }
  return CStateManagerIOWin::FrameBegin(queue);
}

bool CHUDIOWin::RequestToCapturePreUIScreenShot(const rstl::ncrc_ptr< CSimpleGeomSceneNodeCreateData >& geometry) {
  if (mScreenShotState != kSSS_None || geometry.get() == nullptr) {
    return false;
  }
  mScreenShotGeometry = geometry;
  mScreenShotState = kSSS_CaptureRequested;
  return true;
}

bool CHUDIOWin::RequestToReleasePreUIScreenShot() {
  if (mScreenShotState != kSSS_Ready) {
    return false;
  }
  mScreenShotState = kSSS_ReleaseRequested;
  return true;
}

bool CHUDIOWin::WaitingForRequestComplete() const {
  switch (mScreenShotState) {
  case kSSS_CaptureRequested:
  case kSSS_Capture:
  case kSSS_CaptureWait:
  case kSSS_ReleaseRequested:
  case kSSS_Release:
  case kSSS_ReleaseWait:
    return true;
  default:
    return false;
  }
}

CIOWin::EMessageResult CHUDIOWin::UpdateRenderState(float dt, CArchitectureQueue& queue) {
  const EMessageResult result = CStateManagerIOWin::UpdateRenderState(dt, queue);
  UpdateScreenShotState();
  return result;
}

void CHUDIOWin::UpdateScreenShotState() {
  switch (mScreenShotState) {
  case kSSS_CaptureRequested:
    mScreenShotState = kSSS_Capture;
    break;
  case kSSS_Capture:
    mFramesToWait = 1;
    mScreenShotState = kSSS_CaptureWait;
    break;
  case kSSS_CaptureWait:
    if (mFramesToWait-- <= 0) {
      mScreenShotState = mScreenShotGeometry->TextureToken().get() == nullptr ? kSSS_Error : kSSS_Ready;
      mScreenShotGeometry = rstl::ncrc_ptr< CSimpleGeomSceneNodeCreateData >();
    }
    break;
  case kSSS_ReleaseRequested:
    mScreenShotState = kSSS_Release;
    break;
  case kSSS_Release:
    mFramesToWait = 1;
    mScreenShotState = kSSS_ReleaseWait;
    break;
  case kSSS_ReleaseWait:
    if (mFramesToWait-- <= 0) {
      mScreenShotState = kSSS_None;
    }
    break;
  default:
    break;
  }
}
