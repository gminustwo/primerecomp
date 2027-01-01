#include "MetroidPrime/Components/CSniperPointGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAIPostOwnerGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSniperPoint.hpp"

static const EGOComponentType kPostOwnerType = EGOComponentType(0x71a1c997); // CAIPostOwnerGOC

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_OwnerArrived = {0xc77be14a};

COMPONENT_CASTS_SOURCE(CSniperPointGOC, 0xbc5eb9d5)

CSniperPointGOC::CSniperPointGOC(SGOComponentInfo& info)
: IAIPostGOC(info)
, mReservedBy(kInvalidUniqueId)
, mDirectlyLinkingCreatures(0)
, mFactions(Properties< SLdrSniperPoint >().mFactionFlags.mFactions) {}

COMPONENT_TYPE_SOURCE(CSniperPointGOC, 0xbc5eb9d5)

void CSniperPointGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CSniperPointGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {}

CSniperPointGOC::~CSniperPointGOC() {}

void CSniperPointGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_SniperPoints)->RemoveObject(*this);
}

void CSniperPointGOC::SetFunctorsActive(CStateManager& mgr, bool active) {}

void CSniperPointGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (IsReallyActive()) {
    EntityGOC()
        ->GetArea()
        ->GameObjectSmallList(NGameObjectList::kSL_SniperPoints)
        ->AddObject(mgr.GetObjectManager(), *this, false);
  }
}

void CSniperPointGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  IGameObjectSmallList* list = EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_SniperPoints);
  if (active) {
    list->UpdateObjectInList(mgr.GetObjectManager(), *this, NGameObjectList::kU_OnlyAdd);
  } else {
    list->RemoveObject(*this);
  }
}

bool CSniperPointGOC::TryReserve(CStateManager& mgr, const CEntityGOC& entity) {
  if (mReservedBy != kInvalidUniqueId && mReservedBy != entity.GetUniqueId()) {
    CGameObjectComponent* component = mgr.ObjectManager().ComponentById(mReservedBy);
    if (component == nullptr || component->EntityGOC() == nullptr) {
      return false;
    }
    const TUniqueId ownerId = component->EntityGOC()->GetFirstComponentByComponentType(kPostOwnerType);
    if (ownerId != kInvalidUniqueId) {
      if (CGameObjectComponent* owner = mgr.ObjectManager().ComponentById(ownerId)) {
        static_cast< CAIPostOwnerGOC* >(owner)->ReleasePost(mgr);
      }
    }
  }
  mReservedBy = entity.GetUniqueId();
  return true;
}

bool CSniperPointGOC::IsReserved() const { return mReservedBy != kInvalidUniqueId; }

bool CSniperPointGOC::IsReservedBy(TUniqueId id) const { return mReservedBy == id; }

void CSniperPointGOC::Release(TUniqueId id) {
  if (mReservedBy == id) {
    mReservedBy = kInvalidUniqueId;
  }
}

void CSniperPointGOC::DecrementDirectlyLinkingCreatures() { --mDirectlyLinkingCreatures; }

void CSniperPointGOC::NotifyOwnerArrived(CStateManager& mgr) { QueueScriptMsgs(skSE_OwnerArrived, mgr); }

TUniqueId CSniperPointGOC::GetOwnerEntityId() const { return mReservedBy; }

const SLdrAIPostCommonData& CSniperPointGOC::GetCommonData() const {
  return Properties< SLdrSniperPoint >().mAIPostCommonData;
}

COMPONENT_CONSTRUCT(CSniperPointGOC)
COMPONENT_SIZE(CSniperPointGOC)
