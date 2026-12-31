#include "MetroidPrime/Components/CDrivableGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"

COMPONENT_CASTS_SOURCE(CDrivableGOC, 0x244019eb)

CDrivableGOC::CDrivableGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, x40_(kInvalidUniqueId)
, x44_(kInvalidUniqueId) {}

CDrivableGOC::~CDrivableGOC() {}

COMPONENT_TYPE_SOURCE(CDrivableGOC, 0x244019eb)

COMPONENT_INTERFACE_SOURCE(CDrivableGOC, 0x244019eb)

void CDrivableGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  }
}

void CDrivableGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CDrivableGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CDrivableGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  EntityGOC()->SetDrivable();
}

COMPONENT_CONSTRUCT(CDrivableGOC)
COMPONENT_SIZE(CDrivableGOC)
