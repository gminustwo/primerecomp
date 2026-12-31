#include "MetroidPrime/ScriptObjects/CScriptTimerMP1.hpp"

#include "Kyoto/CRandom16.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/TCastTo.hpp"

void* CScriptTimerMP1::TypesMatch(int type) const {
  if (type == kTI_CScriptTimerMP1) {
    return const_cast< CScriptTimerMP1* >(this);
  }
  return CEntityMP1::TypesMatch(type);
}

CScriptTimerMP1::CScriptTimerMP1(const CEntityInfoMP1& info, float startTime, float maxRandomDelay,
                                 bool loop, bool autoStart, bool keepRunning)
: CEntityMP1(info)
, mStartFrame(0)
, mTime(startTime)
, mStartTime(startTime)
, mMaxRandomDelay(maxRandomDelay)
, mLoop(loop)
, mAutoStart(autoStart)
, mKeepRunning(keepRunning)
, mIsTiming(autoStart) {}

CScriptTimerMP1::~CScriptTimerMP1() {}

void CScriptTimerMP1::Reset(CStateManager& mgr) {
  mTime = mStartTime + Area()->Random().Float() * mMaxRandomDelay;
}

void CScriptTimerMP1::StartTiming(const CStateManager& mgr) {
  mIsTiming = true;
  mStartFrame = mgr.GetFrameCount();
}

void CScriptTimerMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender,
                                      CStateManager& mgr) {
  if (GetActive()) {
    switch (msg) {
    case kSM_Start:
      StartTiming(mgr);
      break;
    case kSM_Stop:
      mIsTiming = false;
      break;
    case kSM_Reset:
      Reset(mgr);
      if (mAutoStart) {
        StartTiming(mgr);
      }
      break;
    case kSM_StopAndReset:
      Reset(mgr);
      mIsTiming = false;
      break;
    case kSM_ResetAndStart:
      Reset(mgr);
      StartTiming(mgr);
      break;
    default:
      break;
    }
  }
  CEntityMP1::AcceptScriptMsg(msg, sender, mgr);
}

void CScriptTimerMP1::ApplyTime(float dt, CStateManager& mgr) {
  if (mTime > 0.f && GetActive() && mStartFrame != mgr.GetFrameCount()) {
    mTime -= dt;
    if (mTime <= 0.f) {
      SendScriptMsgs(kSS_Zero, mgr, kSM_None);
      if (mKeepRunning) {
        Reset(mgr);
      } else {
        mIsTiming = false;
        if (mLoop) {
          Reset(mgr);
          if (mAutoStart) {
            mIsTiming = true;
          }
        }
      }
    }
  }
}

void CScriptTimerMP1::Think(float dt, CStateManager& mgr) {
  if (GetActive() && IsTiming()) {
    ApplyTime(dt, mgr);
  }
}
