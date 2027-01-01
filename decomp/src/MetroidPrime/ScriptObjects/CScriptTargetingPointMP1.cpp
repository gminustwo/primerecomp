#include "MetroidPrime/ScriptObjects/CScriptTargetingPointMP1.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"

void* CScriptTargetingPointMP1::TypesMatch(int type) const {
  if (type == kTI_CScriptTargetingPointMP1) {
    return const_cast< CScriptTargetingPointMP1* >(this);
  }
  return CActorMP1::TypesMatch(type);
}

CScriptTargetingPointMP1::CScriptTargetingPointMP1(const CEntityInfoMP1& info,
                                                   const CTransform4f& xf)
: CActorMP1(info, xf, CModelDataMP1(), CMaterialListMP1(kMT_NoStepLogic), CActorParametersMP1(),
            kInvalidUniqueId)
, mInUse(false)
, mOccupant(kInvalidUniqueId)
, mTimeRemaining(0.f) {}

void CScriptTargetingPointMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender,
                                               CStateManager& mgr) {
  CActorMP1::AcceptScriptMsg(msg, sender, mgr);
  switch (msg) {
  case kSM_Activate:
  case kSM_Deactivate:
    SendScriptMsgs(kSS_Attack, mgr, kSM_None);
    break;
  default:
    break;
  }
}

bool CScriptTargetingPointMP1::GetLocked() const { return GetConnectionList().size() > 0; }

bool CScriptTargetingPointMP1::GetInUse(TUniqueId id) const {
  return mInUse || mTimeRemaining > 0.f ||
         (mOccupant != kInvalidUniqueId && id != kInvalidUniqueId && id != mOccupant);
}

void CScriptTargetingPointMP1::SetInUse(bool inUse) {
  mInUse = inUse;
  if (!inUse) {
    mTimeRemaining = 2.f;
  }
}

void CScriptTargetingPointMP1::Think(float dt, CStateManager& mgr) {
  if (mTimeRemaining > 0.f) {
    mTimeRemaining -= dt;
  }
}

void CScriptTargetingPointMP1::AddToRenderer(const CFrustumPlanes& planes,
                                             const CStateManager& mgr) const {}

void CScriptTargetingPointMP1::Render(const CStateManager& mgr) const {}
