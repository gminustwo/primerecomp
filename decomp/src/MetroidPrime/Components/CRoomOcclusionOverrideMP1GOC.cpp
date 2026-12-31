#include "MetroidPrime/Components/CRoomOcclusionOverrideMP1GOC.hpp"

#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"

COMPONENT_CASTS_SOURCE(CRoomOcclusionOverrideMP1GOC, 0x6ea08bad)

CRoomOcclusionOverrideMP1GOC::CRoomOcclusionOverrideMP1GOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {}

CRoomOcclusionOverrideMP1GOC::~CRoomOcclusionOverrideMP1GOC() {}

COMPONENT_TYPE_SOURCE(CRoomOcclusionOverrideMP1GOC, 0x6ea08bad)

COMPONENT_INTERFACE_SOURCE(CRoomOcclusionOverrideMP1GOC, 0x6ea08bad)

void CRoomOcclusionOverrideMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CRoomOcclusionOverrideMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CRoomOcclusionOverrideMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CRoomOcclusionOverrideMP1GOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  EntityGOC()->GetArea()->ConnectAreaLoadedCallback(
      TFunctorR< void, CStateManager& >(this, &CRoomOcclusionOverrideMP1GOC::AreaLoadedCallback));
}

void CRoomOcclusionOverrideMP1GOC::AreaLoadedCallback(CStateManager& mgr) {
  const rstl::ncrc_ptr< CAreaGameLogicMP1 > gameLogic = EntityGOC()->GetArea()->GameLogicMP1();
  if (gameLogic) {
    gameLogic->SetOcclusionState(mgr, NGameAreaMP1::kOS_Visible);
  }
}

COMPONENT_CONSTRUCT(CRoomOcclusionOverrideMP1GOC)
COMPONENT_SIZE(CRoomOcclusionOverrideMP1GOC)
