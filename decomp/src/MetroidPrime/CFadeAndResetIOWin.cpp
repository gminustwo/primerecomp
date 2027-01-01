#include "MetroidPrime/CFadeAndResetIOWin.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Graphics/CRenderJobProxy.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "MetroidPrime/CArchitectureMessage.hpp"
#include "MetroidPrime/CGameAuxRenderJob.hpp"
#include "MetroidPrime/CLoadingScreenIOWin.hpp"
#include "MetroidPrime/NGameAuxRenderJob.hpp"
#include "rstl/string.hpp"

static inline CRenderJobProxy* MakeRenderJob(const rstl::ncrc_ptr< IRenderJobBuilder >& builder) {
  return NEW CRenderJobProxy(builder);
}

CFadeAndResetIOWin::CFadeAndResetIOWin(CArchMsgParmQuitGameplay::EQuitGameplayType type, EFadeAudio fadeAudio)
: CIOWin(rstl::string_l("CFadeAndReset"))
, mFade(0.f)
, mBlackTicks(0)
, mQuitType(type)
, mFadeAudio(fadeAudio == kFA_Yes)
, mRenderJob(MakeRenderJob(rstl::make_ncrc_ptr< CTemplatedRenderJobBuilder< CGameAuxRenderJob > >())) {}

CFadeAndResetIOWin::~CFadeAndResetIOWin() {
  if (mFadeAudio) {
    CAudioManager::SetMasterVolume(1.f);
  }
}

CIOWin::EMessageResult CFadeAndResetIOWin::OnMessage(const CArchitectureMessage& message, CArchitectureQueue& queue,
                                                     CIOWinUtils&) {
  switch (message.GetType()) {
  case kAM_TimerTick: {
    const CArchMsgParmTimerTick& tick = NArchMsg::GetParm_TimerTick(message);
    if (mFade < 1.f) {
      mFade = __builtin_fminf(mFade + tick.mDeltaTime, 1.f);
      if (mFadeAudio) {
        CAudioManager::SetMasterVolume(1.f - mFade);
      }
    } else {
      ++mBlackTicks;
    }
    break;
  }
  case kAM_FrameEnd:
    if (mFade >= 1.f && mBlackTicks >= 5) {
      if (CLoadingScreenIOWin* const loading = CLoadingScreenIOWin::Instance()) {
        loading->FadeIn(CLoadingScreenIOWin::kSB_Yes);
      }
      queue.Push(NArchMsg::CreateMsg_QuitGameplay(mQuitType));
      return kMR_RemoveIOWin;
    }
    break;
  default:
    break;
  }
  return kMR_Normal;
}

bool CFadeAndResetIOWin::RequiresDraw(const CGameDrawState&) const { return true; }

void CFadeAndResetIOWin::Draw(const CGameDrawState&, const CIOWinUtils&) const {
  if (mFade > 0.f) {
    mRenderJob->SendMsg(NGameAuxRenderJob::build_exec_task_msg(
        NGameAuxRenderJob::build_blend_screen_task(CColor4f(0.f, 0.f, 0.f, mFade))));
  }
}
