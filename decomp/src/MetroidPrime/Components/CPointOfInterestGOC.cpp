#include "MetroidPrime/Components/CPointOfInterestGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/IGameObjectSmallList.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPointOfInterest.hpp"

COMPONENT_CASTS_SOURCE(CPointOfInterestGOC, 0xafb53a8c)

CPointOfInterestGOC::CPointOfInterestGOC(SGOComponentInfo& info)
: IAIPostGOC(info)
, mOwnerId(kInvalidUniqueId) {}

COMPONENT_TYPE_SOURCE(CPointOfInterestGOC, 0xafb53a8c)

void CPointOfInterestGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

CPointOfInterestGOC::~CPointOfInterestGOC() {}

void CPointOfInterestGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_PointsOfInterest)->RemoveObject(*this);
}

void CPointOfInterestGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (IsReallyActive()) {
    EntityGOC()
        ->GetArea()
        ->GameObjectSmallList(NGameObjectList::kSL_PointsOfInterest)
        ->AddObject(mgr.GetObjectManager(), *this, false);
  }
}

void CPointOfInterestGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  IGameObjectSmallList* list = EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_PointsOfInterest);
  if (active) {
    list->UpdateObjectInList(mgr.GetObjectManager(), *this, NGameObjectList::kU_OnlyAdd);
  } else {
    list->RemoveObject(*this);
  }
}

// Whoever is nearer can take it from its owner.
bool CPointOfInterestGOC::TryReserve(CStateManager& mgr, const CEntityGOC& entity) {
  if (mOwnerId != kInvalidUniqueId) {
    const CGameObjectComponent* owner = mgr.GetObjectManager().GetComponentById(mOwnerId);
    float ownerDistance = 3.4028235e+38f;
    if (owner != nullptr && owner->EntityGOC() != nullptr) {
      ownerDistance =
          (owner->EntityGOC()->Placement().mTranslation - EntityGOC()->Placement().mTranslation).MagSquared();
    }
    if (ownerDistance < (entity.Placement().mTranslation - EntityGOC()->Placement().mTranslation).MagSquared()) {
      return false;
    }
  }
  mOwnerId = entity.GetUniqueId();
  return true;
}

bool CPointOfInterestGOC::IsReserved() const {
  return mOwnerId != kInvalidUniqueId;
}

void CPointOfInterestGOC::Release(TUniqueId id) {
  if (mOwnerId == id) {
    mOwnerId = kInvalidUniqueId;
  }
}

bool CPointOfInterestGOC::IsReservedBy(TUniqueId id) const {
  return mOwnerId == id;
}

TUniqueId CPointOfInterestGOC::GetOwnerEntityId() const {
  return mOwnerId;
}

const SLdrAIPostCommonData& CPointOfInterestGOC::GetCommonData() const {
  return Properties< SLdrPointOfInterest >().mAIPostCommonData;
}

COMPONENT_CONSTRUCT(CPointOfInterestGOC)
COMPONENT_SIZE(CPointOfInterestGOC)
