#include "MetroidPrime/Components/CCreatureActionBroadcasterGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCreatureBaseGOC.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/GameObjectSmallLists.hpp"
#include "MetroidPrime/IGameObjectSmallList.hpp"
#include "MetroidPrime/NGeneration.hpp"
#include "rstl/reserve_more.hpp"

enum { kUE_Shout = 0x4e6f }; // guess

COMPONENT_CASTS_SOURCE(CCreatureActionBroadcasterGOC, 0xa3fe9467)

CCreatureActionBroadcasterGOC::CCreatureActionBroadcasterGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info) {}

COMPONENT_TYPE_SOURCE(CCreatureActionBroadcasterGOC, 0xa3fe9467)

void CCreatureActionBroadcasterGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CCreatureActionBroadcasterGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CCreatureActionBroadcasterGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mListeners.clear();
}

CCreatureActionBroadcasterGOC::~CCreatureActionBroadcasterGOC() {}

void CCreatureActionBroadcasterGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  ICreatureComponentGOC::EntityLoaded(mgr, info);
  AddAnimationUserEventHandlers(mgr);
}

void CCreatureActionBroadcasterGOC::AddAnimationUserEventHandlers(CStateManager& mgr) {
  if (CAnimationControllerGOC* const controller =
          FindComponent< CAnimationControllerGOC >(mgr, *EntityGOC(), kGOC_AnimationController)) {
    controller->UserEventRouter().AddHandler(kUE_Shout, {this, &CCreatureActionBroadcasterGOC::HandleShoutAnimEvent});
  }
}

NGeneration::EResetResult
CCreatureActionBroadcasterGOC::ResetForGeneration(CStateManager& mgr, const NGeneration::SGenerateOptions& options) {
  return NGeneration::EResetResult(0);
}

void CCreatureActionBroadcasterGOC::NotifyAction(CStateManager& mgr, NCreature::EBroadcastAction action) {
  const TCreatureBaseList* const creatures = static_cast< const TCreatureBaseList* >(
      EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_Creatures));
  if (creatures == nullptr) {
    return;
  }
  for (const CCreatureBaseGOC* creature = creatures->GetObjects().first(); creature != nullptr;
       creature = creature->GetNextCreature()) {
    if (GetEntityUniqueId() != creature->GetEntityUniqueId()) {
      if (CCreatureActionBroadcasterGOC* const broadcaster = FindComponent< CCreatureActionBroadcasterGOC >(
              mgr, *creature->EntityGOC(), kGOC_CreatureActionBroadcaster)) {
        broadcaster->NotifyOtherCreatureAction(mgr, GetEntityUniqueId(), action);
      }
    }
  }
}

void CCreatureActionBroadcasterGOC::NotifyOtherCreatureAction(CStateManager& mgr, TUniqueId creature,
                                                              NCreature::EBroadcastAction action) {
  for (const TCreatureActionListenCallback& callback : mListeners) {
    callback(mgr, creature, action);
  }
}

void CCreatureActionBroadcasterGOC::ConnectCreatureActionListen(const TCreatureActionListenCallback& callback) {
  rstl::reserve_more(mListeners, 1);
  mListeners.push_back(callback);
}

void CCreatureActionBroadcasterGOC::HandleShoutAnimEvent(CStateManager& mgr, const CAnimUserNotify& notify) {
  if (notify.GetValue() == 0) {
    NotifyAction(mgr, NCreature::EBroadcastAction(0));
  }
}

COMPONENT_CONSTRUCT(CCreatureActionBroadcasterGOC)
COMPONENT_SIZE(CCreatureActionBroadcasterGOC)
