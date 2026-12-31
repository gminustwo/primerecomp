#include "MetroidPrime/Components/CAreaOcclusionModifierMP1GOC.hpp"

#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"

COMPONENT_CASTS_SOURCE(CAreaOcclusionModifierMP1GOC, 0x8b8689d)

CAreaOcclusionModifierMP1GOC::CAreaOcclusionModifierMP1GOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CAreaOcclusionModifierMP1GOC::~CAreaOcclusionModifierMP1GOC() {}

COMPONENT_TYPE_SOURCE(CAreaOcclusionModifierMP1GOC, 0x8b8689d)

COMPONENT_INTERFACE_SOURCE(CAreaOcclusionModifierMP1GOC, 0x8b8689d)

void CAreaOcclusionModifierMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x48465bd1:
    OnAction_SetAreaVisible(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 0x617e5b1e:
    OnAction_SetAreaOccluded(mgr, msg);
    break;
  }
}

void CAreaOcclusionModifierMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CAreaOcclusionModifierMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CAreaOcclusionModifierMP1GOC::OnAction_SetAreaOccluded(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    const rstl::ncrc_ptr< CAreaGameLogicMP1 > logic = EntityGOC()->GetArea()->GameLogicMP1();
    logic->SetOcclusionState(mgr, NGameAreaMP1::kOS_Occluded);
  }
}

void CAreaOcclusionModifierMP1GOC::OnAction_SetAreaVisible(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    const rstl::ncrc_ptr< CAreaGameLogicMP1 > logic = EntityGOC()->GetArea()->GameLogicMP1();
    logic->SetOcclusionState(mgr, NGameAreaMP1::kOS_Visible);
  }
}

COMPONENT_CONSTRUCT(CAreaOcclusionModifierMP1GOC)
COMPONENT_SIZE(CAreaOcclusionModifierMP1GOC)
