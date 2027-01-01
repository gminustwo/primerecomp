#include "MetroidPrime/Components/CRegisterEntityGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRegisterEntity.hpp"

static const NScriptMsg::EScriptLink skSL_Entity = {0x19245c17}; // the name is a guess

COMPONENT_CASTS_SOURCE(CRegisterEntityGOC, 0xcb54e84d)

CRegisterEntityGOC::~CRegisterEntityGOC() {}

COMPONENT_TYPE_SOURCE(CRegisterEntityGOC, 0xcb54e84d)

COMPONENT_INTERFACE_SOURCE(CRegisterEntityGOC, 0xcb54e84d)

void CRegisterEntityGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

CRegisterEntityGOC::CRegisterEntityGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mName(Properties< SLdrRegisterEntity >().x8_)
, mRegisteredId(kInvalidUniqueId) {}

void CRegisterEntityGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  DeregisterEntities();
}

void CRegisterEntityGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (IsReallyActive()) {
    RegisterEntities(mgr);
  }
}

void CRegisterEntityGOC::RegisterEntities(CStateManager& mgr) {
  if (mRegisteredId != kInvalidUniqueId) {
    return;
  }
  mRegisteredId = EntityGOC()->GetUniqueId();
  if (HasLinkedObject(mgr.GetObjectManager(), skSL_Entity)) {
    mRegisteredId = FindLinkedObject(mgr.GetObjectManager(), skSL_Entity);
  }
  const CGameObjectComponent* component = mgr.GetObjectManager().GetComponentByIdEvenIfInLimbo(mRegisteredId);
  if (component != nullptr && component->EntityGOC() != nullptr) {
    EntityGOC()->GetArea()->RegisterEntity(mName, *component->EntityGOC());
  } else {
    mRegisteredId = kInvalidUniqueId;
  }
}

void CRegisterEntityGOC::DeregisterEntities() {
  if (mRegisteredId != kInvalidUniqueId) {
    EntityGOC()->GetArea()->DeregisterEntity(mName, mRegisteredId);
    mRegisteredId = kInvalidUniqueId;
  }
}

void CRegisterEntityGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    RegisterEntities(mgr);
  } else {
    DeregisterEntities();
  }
}

COMPONENT_CONSTRUCT(CRegisterEntityGOC)
COMPONENT_SIZE(CRegisterEntityGOC)
