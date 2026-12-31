#include "MetroidPrime/ScriptObjects/CScriptCameraWaypointMP1.hpp"

#include "Kyoto/CRandom16.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/vector.hpp"

void* CScriptCameraWaypointMP1::TypesMatch(int type) const {
  if (type == kTI_CScriptCameraWaypointMP1) {
    return const_cast< CScriptCameraWaypointMP1* >(this);
  }
  return CActorMP1::TypesMatch(type);
}

CScriptCameraWaypointMP1::CScriptCameraWaypointMP1(const CEntityInfoMP1& info, const CTransform4f& xf, float fov,
                                                   uint x)
: CActorMP1(info, xf, CModelDataMP1(), CMaterialListMP1(kMT_NoStepLogic), CActorParametersMP1(), kInvalidUniqueId)
, mHFov(fov)
, x1ec_(x) {}

CScriptCameraWaypointMP1::~CScriptCameraWaypointMP1() {}

void CScriptCameraWaypointMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  CActorMP1::AcceptScriptMsg(msg, sender, mgr);
  if (msg == kSM_Arrived && GetActive()) {
    SendScriptMsgs(kSS_Arrived, mgr, kSM_None);
  }
}

TUniqueId CScriptCameraWaypointMP1::NextWaypoint(CStateManager& mgr) {
  rstl::vector< TUniqueId > ids;
  for (auto it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
    if (IsMP1Connection(mgr, *it, kSS_Arrived, kSM_Next, true)) {
      const TUniqueId id = GameLogicMP1(mgr).GetIdForScript(it->GetTarget());
      if (id != kInvalidUniqueId) {
        ids.reserve_back(1);
        ids.push_back(id);
      }
    }
  }
  return ids.empty() ? kInvalidUniqueId : ids[Area()->Random().RangeI(0, ids.size() - 1)];
}

void CScriptCameraWaypointMP1::AddToRenderer(const CFrustumPlanes&, const CStateManager&) const {}

void CScriptCameraWaypointMP1::Render(const CStateManager&) const {}
