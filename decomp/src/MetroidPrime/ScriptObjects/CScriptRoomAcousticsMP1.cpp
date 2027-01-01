#include "MetroidPrime/ScriptObjects/CScriptRoomAcousticsMP1.hpp"

#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/TCastTo.hpp"

TAreaId CScriptRoomAcousticsMP1::sCurrentArea = kInvalidAreaUniqueId;

CScriptRoomAcousticsMP1::CScriptRoomAcousticsMP1(
    const CEntityInfoMP1& info, int volumeScale, bool revHi, bool revHiDis, float revHiTime, float revHiPreDelay,
    float revHiDamping, float revHiColoration, float revHiCrosstalk, float revHiMix, bool chorus, float baseDelay,
    float variation, float period, bool revStd, bool revStdDis, float revStdTime, float revStdPreDelay,
    float revStdDamping, float revStdColoration, float revStdMix, bool delay, int delayL, int delayR, int delayS,
    int feedbackL, int feedbackR, int feedbackS, int outputL, int outputR, int outputS)
: CEntityMP1(info)
, mVolumeScale(volumeScale)
, mRevHi(revHi)
, mRevHiDis(revHiDis)
, mRevHiInfo(revHiTime, revHiPreDelay, revHiDamping, revHiColoration, revHiCrosstalk, revHiMix)
, mChorus(chorus)
, mChorusInfo(baseDelay, variation, period)
, mRevStd(revStd)
, mRevStdDis(revStdDis)
, mRevStdInfo(revStdTime, revStdPreDelay, revStdDamping, revStdColoration, revStdMix)
, mDelay(delay)
, mDelayInfo(delayL, delayR, delayS, feedbackL, feedbackR, feedbackS, outputL, outputR, outputS) {}

void* CScriptRoomAcousticsMP1::TypesMatch(int type) const {
  if (type == kTI_CScriptRoomAcousticsMP1) {
    return const_cast< CScriptRoomAcousticsMP1* >(this);
  }
  return CEntityMP1::TypesMatch(type);
}

void CScriptRoomAcousticsMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  CEntityMP1::AcceptScriptMsg(msg, sender, mgr);

  switch (msg) {
  case kSM_Activate:
    EnableAuxCallbacks();
    break;
  case kSM_Deactivate:
    if (sCurrentArea == GetAreaId()) {
      DisableAuxCallbacks();
    }
    break;
  default:
    break;
  }
}

void CScriptRoomAcousticsMP1::EnableAuxCallbacks() {
  if (!GetActive()) {
    return;
  }
  NMP1AudioUtils::CScriptRoomAcoustics_EnableAuxCallbacks();
  sCurrentArea = GetAreaId();
}

void CScriptRoomAcousticsMP1::DisableAuxCallbacks() {
  sCurrentArea = kInvalidAreaUniqueId;
  NMP1AudioUtils::CScriptRoomAcoustics_DisableAuxCallbacks();
}

void CScriptRoomAcousticsMP1::Think(float dt, CStateManager& mgr) {}
