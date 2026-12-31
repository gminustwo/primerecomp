#include "MetroidPrime/Components/CFleePointGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/IGameObjectSmallList.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFleePoint.hpp"

COMPONENT_CASTS_SOURCE(CFleePointGOC, 0xc55dc4e)

CFleePointGOC::CFleePointGOC(SGOComponentInfo& info)
: IAIPostGOC(info)
, mOwnerId(kInvalidUniqueId) {}

CFleePointGOC::~CFleePointGOC() {}

COMPONENT_TYPE_SOURCE(CFleePointGOC, 0xc55dc4e)

void CFleePointGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  }
}

void CFleePointGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  IAIPostGOC::AreaEntitiesLoaded(mgr);
  if (IsReallyActive()) {
    EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_FleePoints)->AddObject(mgr.ObjectManager(), *this, false);
  }
}

void CFleePointGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  IGameObjectSmallList* const list = EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_FleePoints);
  if (active) {
    list->UpdateObjectInList(mgr.ObjectManager(), *this, NGameObjectList::kU_OnlyAdd);
  } else {
    list->RemoveObject(*this);
  }
}

void CFleePointGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_FleePoints)->RemoveObject(*this);
}

bool CFleePointGOC::TryReserve(CStateManager& mgr, const CEntityGOC& entity) {
  if (mOwnerId == kInvalidUniqueId || mOwnerId == entity.GetUniqueId()) {
    mOwnerId = entity.GetUniqueId();
    return true;
  }
  return false;
}

bool CFleePointGOC::IsReserved() const { return mOwnerId != kInvalidUniqueId; }

bool CFleePointGOC::IsReservedBy(TUniqueId id) const { return mOwnerId == id; }

void CFleePointGOC::Release(TUniqueId id) {
  if (mOwnerId == id) {
    mOwnerId = kInvalidUniqueId;
  }
}

TUniqueId CFleePointGOC::GetOwnerEntityId() const { return mOwnerId; }

const SLdrAIPostCommonData& CFleePointGOC::GetCommonData() const {
  return Properties< SLdrFleePoint >().mAIPostCommonData;
}

COMPONENT_CONSTRUCT(CFleePointGOC)
COMPONENT_SIZE(CFleePointGOC)
