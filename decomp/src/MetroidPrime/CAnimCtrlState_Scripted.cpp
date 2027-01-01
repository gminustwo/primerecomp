#include "MetroidPrime/CAnimCtrlState_Scripted.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CAnimationController.hpp"

using namespace NAnimationController;

CAnimCtrlState_Scripted::CScriptedData::CScriptedData(const CAnimPlaybackParms& parms, ELoopAnimation loop,
                                                      float duration)
: mParms(parms), mDuration(duration), mLoop(loop == kLA_Yes) {}

CAnimCtrlState_Scripted::CAnimCtrlState_Scripted()
: mCurrent(CAnimPlaybackParms(-1, rstl::optional_object< CVector2f >()), kLA_No, 0.f), mTimeLeft(0.f) {}

void CAnimCtrlState_Scripted::Reset() { mRequest.clear(); }

void CAnimCtrlState_Scripted::Update(CStateManager& mgr, CAnimationController& controller, EFSMStateMsg msg,
                                     float dt) {
  switch (msg) {
  case kFSM_Activate:
    PlayScripted(controller, *mRequest);
    mRequest.clear();
    break;
  case kFSM_Update:
    mTimeLeft = CMath::FastMax(0.f, mTimeLeft - dt);
    break;
  default:
    break;
  }
}

void CAnimCtrlState_Scripted::PlayScripted(CAnimationController& controller, const CScriptedData& data) {
  if (data.mParms.GetAnim() != -1) {
    mCurrent = data;
    mTimeLeft = mCurrent.mLoop ? mCurrent.mDuration : 0.f;
    controller.SetCurrentAnimation(CAnimationController::SAnimationParameters(
        mCurrent.mParms, mCurrent.mLoop ? kLA_Yes : kLA_No, kMM_None));
  }
}

bool CAnimCtrlState_Scripted::IsOver(const CAnimationController& controller) const {
  if (mCurrent.mLoop) {
    if (controller.IsLoopBroken()) {
      return true;
    }
    return mCurrent.mDuration > 0.f ? mTimeLeft <= 0.f : false;
  }
  return controller.IsAnimOver();
}

void CAnimCtrlState_Scripted::IssueScriptedRequest(const CAnimPlaybackParms& parms, ELoopAnimation loop,
                                                   float duration) {
  mRequest = CScriptedData(parms, loop, duration);
}
