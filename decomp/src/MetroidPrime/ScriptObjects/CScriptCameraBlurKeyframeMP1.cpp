#include "MetroidPrime/ScriptObjects/CScriptCameraBlurKeyframeMP1.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Components/CCameraBlurKeyframeMP1GOC.hpp"

CScriptCameraBlurKeyframeMP1::CScriptCameraBlurKeyframeMP1(const CEntityInfoMP1& info, uint type, float amount,
                                                           uint unknown, float timeIn, float timeOut)
: CEntityMP1(info)
, mType(NCameraFilterMP1::CCameraBlurPass::EBlurType(type))
, mAmount(amount)
, x24_(unknown)
, mTimeIn(timeIn)
, mTimeOut(timeOut)
, mTimeToIn(-1.f)
, mTimeToOut(-1.f) {}

CScriptCameraBlurKeyframeMP1::~CScriptCameraBlurKeyframeMP1() {}

void CScriptCameraBlurKeyframeMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  CEntityMP1::AcceptScriptMsg(msg, sender, mgr);
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  switch (msg) {
  case kSM_Increment:
    if (GetActive()) {
      logic.CameraBlurPass(CStateManagerGameLogicMP1::kCFS_Three).SetBlur(mType, mAmount, mTimeIn);
      mTimeToIn = mTimeIn;
    }
    break;
  case kSM_Decrement:
    if (GetActive()) {
      logic.CameraBlurPass(CStateManagerGameLogicMP1::kCFS_Three).DisableBlur(mTimeOut);
      mTimeToOut = mTimeOut;
    }
    break;
  default:
    break;
  }
}

void CScriptCameraBlurKeyframeMP1::Think(float dt, CStateManager& mgr) {
  if (CCameraBlurKeyframeMP1GOC* component = CCameraBlurKeyframeMP1GOC::CastToPtr(mOwner)) {
    const NScriptMsg::EScriptEvent& in = component->GetInterpolateInCompleteEvent();
    if (mTimeToIn >= 0.f) {
      mTimeToIn -= dt;
      if (mTimeToIn < 0.f) {
        component->QueueScriptMsgs(in, mgr);
      }
    }
    const NScriptMsg::EScriptEvent& out = component->GetInterpolateOutCompleteEvent();
    if (mTimeToOut >= 0.f) {
      mTimeToOut -= dt;
      if (mTimeToOut < 0.f) {
        component->QueueScriptMsgs(out, mgr);
      }
    }
  }
}
