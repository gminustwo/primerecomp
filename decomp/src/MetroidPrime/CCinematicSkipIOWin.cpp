#include "MetroidPrime/CCinematicSkipIOWin.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Graphics/CRenderJobProxy.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CArchitectureMessage.hpp"
#include "MetroidPrime/CGameAuxRenderJob.hpp"
#include "MetroidPrime/NArchMsg.hpp"
#include "MetroidPrime/NGameAuxRenderJob.hpp"
#include "rstl/string.hpp"

#define NEW new ("NA", nullptr)

static CCinematicSkipIOWin* sInstance;

static const float skFadeTime = 0.5f;

static inline bool IsAbout(float a, float b) { return __builtin_fabsf(a - b) < 1e-5f; }

CCinematicSkipIOWin::CCinematicSkipIOWin(bool blockInput)
: CIOWin(rstl::string_l("CCinematicSkip"))
, mState(kS_FadeIn)
, mFade(0.f)
, mHoldTime(0.1f)
, mBlockInput(blockInput)
, mRenderJob(NEW CRenderJobProxy(rstl::make_ncrc_ptr< CTemplatedRenderJobBuilder< CGameAuxRenderJob > >())) {
  sInstance = this;
}

CCinematicSkipIOWin::~CCinematicSkipIOWin() { sInstance = nullptr; }

CCinematicSkipIOWin* CCinematicSkipIOWin::Instance() { return sInstance; }

CIOWin::EMessageResult CCinematicSkipIOWin::OnMessage(const CArchitectureMessage& message, CArchitectureQueue&,
                                                      CIOWinUtils&) {
  EMessageResult result = kMR_Normal;
  switch (message.GetType()) {
  case kAM_TimerTick:
    UpdateState(NArchMsg::GetParm_TimerTick(message).mDeltaTime, result);
    break;
  case kAM_PausedTimerTick:
    UpdateState(NArchMsg::GetParm_PausedTimerTick(message).mDeltaTime, result);
    break;
  case kAM_UserInput:
    if (mState <= kS_Hold && mBlockInput) {
      result = kMR_Exit;
    }
    break;
  case kAM_QuitGameplay:
    mState = kS_FadeOut;
    break;
  case kAM_FrameEnd:
    if (mState == kS_FadeOut && IsAbout(mFade, 0.f)) {
      result = kMR_RemoveIOWin;
    }
    break;
  default:
    break;
  }
  return result;
}

void CCinematicSkipIOWin::UpdateState(float dt, EMessageResult& result) {
  switch (mState) {
  case kS_FadeIn:
    mFade = __builtin_fminf(mFade + dt, skFadeTime);
    if (IsAbout(mFade, skFadeTime)) {
      mState = kS_Hold;
    }
    if (mBlockInput) {
      result = kMR_Exit;
    }
    break;
  case kS_Hold:
    mHoldTime = __builtin_fmaxf(mHoldTime - dt, 0.f);
    if (IsAbout(mHoldTime, 0.f)) {
      mState = kS_Covered;
    }
    if (mBlockInput) {
      result = kMR_Exit;
    }
    break;
  case kS_FadeOut:
    mFade = __builtin_fmaxf(mFade - dt, 0.f);
    break;
  default:
    break;
  }
}

bool CCinematicSkipIOWin::DoesDrawCoverScreen(const CGameDrawState&) const { return mState == kS_Covered; }

bool CCinematicSkipIOWin::RequiresDraw(const CGameDrawState&) const { return true; }

void CCinematicSkipIOWin::Draw(const CGameDrawState&, const CIOWinUtils&) const {
  if (mFade > 0.f) {
    mRenderJob->SendMsg(NGameAuxRenderJob::build_exec_task_msg(
        NGameAuxRenderJob::build_blend_screen_task(CColor4f(0.f, 0.f, 0.f, mFade / skFadeTime))));
  }
}
