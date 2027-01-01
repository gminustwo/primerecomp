#include "MetroidPrime/Components/CWanderPointGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrWanderPoint.hpp"

COMPONENT_CASTS_SOURCE(CWanderPointGOC, 0xe262f4af)

CWanderPointGOC::CWanderPointGOC(SGOComponentInfo& info)
: IAIPostGOC(info)
, mReservedBy(kInvalidUniqueId) {}

COMPONENT_TYPE_SOURCE(CWanderPointGOC, 0xe262f4af)

void CWanderPointGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CWanderPointGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {}

CWanderPointGOC::~CWanderPointGOC() {}

void CWanderPointGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_WanderPoints)->RemoveObject(*this);
}

void CWanderPointGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (IsReallyActive()) {
    EntityGOC()
        ->GetArea()
        ->GameObjectSmallList(NGameObjectList::kSL_WanderPoints)
        ->AddObject(mgr.GetObjectManager(), *this, false);
  }
}

void CWanderPointGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  IGameObjectSmallList* list = EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_WanderPoints);
  if (active) {
    list->UpdateObjectInList(mgr.GetObjectManager(), *this, NGameObjectList::kU_OnlyAdd);
  } else {
    list->RemoveObject(*this);
  }
}

bool CWanderPointGOC::TryReserve(CStateManager& mgr, const CEntityGOC& entity) {
  if (mReservedBy != kInvalidUniqueId) {
    float reservedDistance = __FLT_MAX__;
    const CGameObjectComponent* component = mgr.GetObjectManager().GetComponentById(mReservedBy);
    if (component != nullptr && component->EntityGOC() != nullptr) {
      reservedDistance = (component->EntityGOC()->Placement().mTranslation - EntityGOC()->Placement().mTranslation)
                             .MagSquared();
    }
    const float distance =
        (entity.Placement().mTranslation - EntityGOC()->Placement().mTranslation).MagSquared();
    if (distance > reservedDistance) {
      return false;
    }
  }
  mReservedBy = entity.GetUniqueId();
  return true;
}

bool CWanderPointGOC::IsReserved() const { return mReservedBy != kInvalidUniqueId; }

void CWanderPointGOC::Release(TUniqueId id) {
  if (mReservedBy == id) {
    mReservedBy = kInvalidUniqueId;
  }
}

bool CWanderPointGOC::IsReservedBy(TUniqueId id) const { return mReservedBy == id; }

float CWanderPointGOC::RecalculateUsageTime(CStateManager& mgr) const {
  const SLdrWanderPoint& properties = Properties< SLdrWanderPoint >();
  const float time = properties.x98_;
  return time +
         (mgr.GetScriptMsgsAllowed() ? properties.x9c_ * EntityGOC()->GetArea()->Random().Float() : 0.f);
}

TUniqueId CWanderPointGOC::GetOwnerEntityId() const { return mReservedBy; }

const SLdrAIPostCommonData& CWanderPointGOC::GetCommonData() const {
  return Properties< SLdrWanderPoint >().mAIPostCommonData;
}

COMPONENT_CONSTRUCT(CWanderPointGOC)
COMPONENT_SIZE(CWanderPointGOC)
