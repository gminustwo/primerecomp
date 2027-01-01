#include "MetroidPrime/Components/CPlayerEventListenerGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/IGameObjectSmallList.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueEventCriteria.hpp"

static const NScriptMsg::EScriptEvent skSE_PlayerEvent = {0xa106ec64}; // the name is a guess

COMPONENT_CASTS_SOURCE(CPlayerEventListenerGOC, 0xf06bbe92)

CPlayerEventListenerGOC::CPlayerEventListenerGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {}

COMPONENT_TYPE_SOURCE(CPlayerEventListenerGOC, 0xf06bbe92)

COMPONENT_INTERFACE_SOURCE(CPlayerEventListenerGOC, 0xf06bbe92)

void CPlayerEventListenerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

CPlayerEventListenerGOC::~CPlayerEventListenerGOC() {}

void CPlayerEventListenerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_PlayerEventListeners)->RemoveObject(*this);
}

void CPlayerEventListenerGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (IsReallyActive()) {
    EntityGOC()
        ->GetArea()
        ->GameObjectSmallList(NGameObjectList::kSL_PlayerEventListeners)
        ->UpdateObjectInList(mgr.GetObjectManager(), *this, NGameObjectList::kU_OnlyAdd);
  }
}

void CPlayerEventListenerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  IGameObjectSmallList* list = EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_PlayerEventListeners);
  if (active) {
    list->UpdateObjectInList(mgr.GetObjectManager(), *this, NGameObjectList::kU_OnlyAdd);
  } else {
    list->RemoveObject(*this);
  }
}

void CPlayerEventListenerGOC::OnPlayerEvent(CStateManager& mgr, const CDataEnumValue& event,
                                            const NScriptMsg::SOriginator& originator) {
  if (IsReallyActive()) {
    const SConnectionRange connections = GetConnectionRange(skSE_PlayerEvent, ETypedefInterfaceType(0xa62a133d));
    for (const SConnection& connection : connections) {
      const SLdrDataEnumValueEventCriteria& criteria =
          static_cast< const SLdrDataEnumValueEventCriteria& >(*connection.mCriteria);
      if (event == criteria.x8_) {
        QueueScriptMessagesForConnection(mgr, connection, rstl::rc_ptr< const SLdrActionPayload >(), originator);
      }
    }
  }
}

COMPONENT_CONSTRUCT(CPlayerEventListenerGOC)
COMPONENT_SIZE(CPlayerEventListenerGOC)
