#include "MetroidPrime/ScriptObjects/CScriptCounterMP1.hpp"

#include "MetroidPrime/TCastTo.hpp"

void* CScriptCounterMP1::TypesMatch(int type) const {
  if (type == kTI_CScriptCounterMP1) {
    return const_cast< CScriptCounterMP1* >(this);
  }
  return CEntityMP1::TypesMatch(type);
}

CScriptCounterMP1::CScriptCounterMP1(const CEntityInfoMP1& info, int initial, int max,
                                     bool autoReset)
: CEntityMP1(info), mInitial(initial), mCurrent(initial), mMax(max), mAutoReset(autoReset) {}

CScriptCounterMP1::~CScriptCounterMP1() {}

void CScriptCounterMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender,
                                        CStateManager& mgr) {
  switch (msg) {
  case kSM_SetToZero:
    if (GetActive()) {
      mCurrent = 0;
      SendScriptMsgs(kSS_Zero, mgr, kSM_None);
      if (mAutoReset) {
        mCurrent = mInitial;
      }
    }
    break;
  case kSM_SetToMax:
    if (GetActive()) {
      mCurrent = mMax;
      SendScriptMsgs(kSS_MaxReached, mgr, kSM_None);
      if (mAutoReset) {
        mCurrent = mInitial;
      }
    }
    break;
  case kSM_Decrement:
    if (GetActive() && mCurrent != 0) {
      --mCurrent;
      if (mCurrent == 0) {
        SendScriptMsgs(kSS_Zero, mgr, kSM_None);
        if (mAutoReset) {
          mCurrent = mInitial;
        }
      }
    }
    break;
  case kSM_Increment:
    if (GetActive() && mCurrent < mMax) {
      if (mCurrent == 0) { // new: the first one counts as opening
        SendScriptMsgs(kSS_Open, mgr, kSM_None);
      }
      ++mCurrent;
      if (mCurrent == mMax) {
        SendScriptMsgs(kSS_MaxReached, mgr, kSM_None);
        if (mAutoReset) {
          mCurrent = mInitial;
        }
      }
    }
    break;
  case kSM_Reset:
    if (GetActive()) {
      mCurrent = mInitial;
    }
    break;
  default:
    break;
  }
  CEntityMP1::AcceptScriptMsg(msg, sender, mgr);
}
