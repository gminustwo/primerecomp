#include "MetroidPrime/ScriptObjects/CScriptAiJumpPointMP1.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaypointMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"

void* CScriptAiJumpPointMP1::TypesMatch(int type) const {
  if (type == kTI_CScriptAiJumpPointMP1) {
    return const_cast< CScriptAiJumpPointMP1* >(this);
  }
  return CActorMP1::TypesMatch(type);
}

CScriptAiJumpPointMP1::CScriptAiJumpPointMP1(const CEntityInfoMP1& info, const CTransform4f& xf,
                                             float apex)
: CActorMP1(info, xf, CModelDataMP1(), CMaterialListMP1(kMT_NoStepLogic), CActorParametersMP1(),
            kInvalidUniqueId)
, mApex(apex)
, mTouchBounds(CAABox(xf.GetTranslation(), xf.GetTranslation()))
, mOccupant(kInvalidUniqueId)
, mCurrentWaypoint(kInvalidUniqueId)
, mNextWaypoint(kInvalidUniqueId)
, mTimeRemaining(0.f)
, mInUse(false) {}

CScriptAiJumpPointMP1::~CScriptAiJumpPointMP1() {}

void CScriptAiJumpPointMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender,
                                            CStateManager& mgr) {
  CActorMP1::AcceptScriptMsg(msg, sender, mgr);
  switch (msg) {
  case kSM_InitializedInArea: {
    CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    for (auto it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
      if (!IsMP1Connection(mgr, *it, kSS_Arrived, kSM_Next, true)) {
        continue;
      }
      const TUniqueId id = logic.GetIdForScript(it->GetTarget());
      if (CScriptWaypointMP1* waypoint =
              TCastToPtr< CScriptWaypointMP1 >(logic.ObjectById(id))) {
        mCurrentWaypoint = id;
        mNextWaypoint = waypoint->NextWaypoint(mgr);
      }
    }
    break;
  }
  default:
    break;
  }
}

bool CScriptAiJumpPointMP1::GetInUse(TUniqueId id) const {
  return mInUse || mTimeRemaining > 0.f ||
         (mOccupant != kInvalidUniqueId && id != kInvalidUniqueId && id != mOccupant);
}

void CScriptAiJumpPointMP1::SetInUse(bool inUse) {
  mInUse = inUse;
  if (!inUse) {
    mTimeRemaining = 2.f;
  }
}

void CScriptAiJumpPointMP1::Think(float dt, CStateManager& mgr) {
  if (mTimeRemaining > 0.f) {
    mTimeRemaining -= dt;
  }
}

void CScriptAiJumpPointMP1::AddToRenderer(const CFrustumPlanes& planes,
                                          const CStateManager& mgr) const {}

void CScriptAiJumpPointMP1::Render(const CStateManager& mgr) const {}

rstl::optional_object< CAABox > CScriptAiJumpPointMP1::GetTouchBounds() const {
  return mTouchBounds;
}
