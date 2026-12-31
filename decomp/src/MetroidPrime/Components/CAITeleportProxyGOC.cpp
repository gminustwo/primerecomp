#include "MetroidPrime/Components/CAITeleportProxyGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/InvalidIds.hpp"

static const NScriptMsg::EScriptLink skLinkedObject = {0x1996d254}; // the name is a guess

COMPONENT_CASTS_SOURCE(CAITeleportProxyGOC, 0x41ad2545)

CAITeleportProxyGOC::CAITeleportProxyGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mLinkedId(kInvalidUniqueId) {}

CAITeleportProxyGOC::~CAITeleportProxyGOC() {}

COMPONENT_TYPE_SOURCE(CAITeleportProxyGOC, 0x41ad2545)

COMPONENT_INTERFACE_SOURCE(CAITeleportProxyGOC, 0x41ad2545)

void CAITeleportProxyGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CAITeleportProxyGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CAITeleportProxyGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CAITeleportProxyGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  mLinkedId = FindLinkedObject(mgr.GetObjectManager(), skLinkedObject);
}

void CAITeleportProxyGOC::NotifyTransformChanged(const CTransform4f& xf) {
  EntityGOC()->SetTransform(xf);
}

COMPONENT_CONSTRUCT(CAITeleportProxyGOC)
COMPONENT_SIZE(CAITeleportProxyGOC)
