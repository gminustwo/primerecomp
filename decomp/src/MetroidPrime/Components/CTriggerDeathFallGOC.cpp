#include "MetroidPrime/Components/CTriggerDeathFallGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CSpawnPointGOC.hpp"
#include "MetroidPrime/Components/CTouchableTriggerGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skTriggerLink = {0x5ede823a};
static const NScriptMsg::EScriptLink skSpawnPointLink = {0x2a79c529};

COMPONENT_CASTS_SOURCE(CTriggerDeathFallGOC, 0xfd46f49e)

CTriggerDeathFallGOC::CTriggerDeathFallGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mTriggerId(kInvalidUniqueId)
, mSpawnPointId(kInvalidUniqueId) {}

COMPONENT_TYPE_SOURCE(CTriggerDeathFallGOC, 0xfd46f49e)

COMPONENT_INTERFACE_SOURCE(CTriggerDeathFallGOC, 0xfd46f49e)

void CTriggerDeathFallGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CTriggerDeathFallGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CTriggerDeathFallGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) { mObjectAddedSlot.reset(); }

void CTriggerDeathFallGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mTriggerId = FindLinkedComponent(mgr.GetObjectManager(), skTriggerLink, EComponentInterfaceType(0x3f069be4));
  if (CTouchableTriggerGOC* trigger =
          CTouchableTriggerGOC::CastToPtr(mgr.ObjectManager().ComponentById(mTriggerId))) {
    mObjectAddedSlot = trigger->AddObjectAddedCallback(
        TFunctorR< void, CStateManager&, const TUniqueId&, CTouchableTriggerGOC& >(this,
                                                                                  &CTriggerDeathFallGOC::ObjectAdded));
  }
  mSpawnPointId = FindLinkedComponent(mgr.GetObjectManager(), skSpawnPointLink, EComponentInterfaceType(0xea30e0b1));
}

void CTriggerDeathFallGOC::ObjectAdded(CStateManager& mgr, const TUniqueId& uniqueId,
                                       CTouchableTriggerGOC& touchableTriggerGOC) {
  if (mSpawnPointId == kInvalidUniqueId) {
    return;
  }
  const CGameObjectComponent* component = mgr.GetObjectManager().GetComponentById(uniqueId);
  if (component != nullptr && component->EntityGOC() != nullptr && component->EntityGOC()->IsPlayer()) {
    if (const CSpawnPointGOC* spawnPoint =
            CSpawnPointGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mSpawnPointId))) {
      mgr.GameData()->SetPlayerDeathFallOverrideSpawnPoint(mgr, *spawnPoint);
    }
  }
}

CTriggerDeathFallGOC::~CTriggerDeathFallGOC() {}

COMPONENT_CONSTRUCT(CTriggerDeathFallGOC)
COMPONENT_SIZE(CTriggerDeathFallGOC)
