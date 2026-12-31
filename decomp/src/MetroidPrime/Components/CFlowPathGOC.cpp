#include "MetroidPrime/Components/CFlowPathGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/IGameObjectSmallList.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFlowPath.hpp"

COMPONENT_CASTS_SOURCE(CFlowPathGOC, 0xf9f62fd4)

CFlowPathGOC::~CFlowPathGOC() {}

COMPONENT_TYPE_SOURCE(CFlowPathGOC, 0xf9f62fd4)

COMPONENT_INTERFACE_SOURCE(CFlowPathGOC, 0xf9f62fd4)

void CFlowPathGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CFlowPathGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {}

CFlowPathGOC::CFlowPathGOC(SGOComponentInfo& info)

: CGameObjectComponent(info), mData(static_cast< const SLdrFlowPath* >(info.mProperties.get())) {}

void CFlowPathGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (IsReallyActive()) {
    EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_FlowPaths)->AddObject(mgr.ObjectManager(), *this, false);
  }
}

void CFlowPathGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  IGameObjectSmallList* const list = EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_FlowPaths);
  if (active) {
    list->AddObject(mgr.ObjectManager(), *this, false);
  } else {
    list->RemoveObject(*this);
  }
}

void CFlowPathGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_FlowPaths)->RemoveObject(*this);
}

CGameObjectComponent* CFlowPathGOC::GetPathControlGOC(const CStateManager& mgr) const {
  const CStateManagerObject& objects = mgr.GetObjectManager();
  return objects.GetComponentById(
      EntityGOC()->GetFirstComponentByInterfaceType(objects, EComponentInterfaceType(0xf0240d23)));
}

CGameObjectComponent* CFlowPathGOC::GetBoostPadGOC(const CStateManager& mgr) const {
  const CStateManagerObject& objects = mgr.GetObjectManager();
  return objects.GetComponentById(
      EntityGOC()->GetFirstComponentByInterfaceType(objects, EComponentInterfaceType(0x854924d1)));
}

COMPONENT_CONSTRUCT(CFlowPathGOC)
COMPONENT_SIZE(CFlowPathGOC)
