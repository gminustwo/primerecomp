#include "MetroidPrime/Components/CBakedLightingPriorityModifierMP1GOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBakedLightingPriorityModifierMP1.hpp"

COMPONENT_CASTS_SOURCE(CBakedLightingPriorityModifierMP1GOC, 0x9feab9b3)

CBakedLightingPriorityModifierMP1GOC::CBakedLightingPriorityModifierMP1GOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CBakedLightingPriorityModifierMP1GOC::~CBakedLightingPriorityModifierMP1GOC() {}

COMPONENT_TYPE_SOURCE(CBakedLightingPriorityModifierMP1GOC, 0x9feab9b3)

COMPONENT_INTERFACE_SOURCE(CBakedLightingPriorityModifierMP1GOC, 0x9feab9b3)

void CBakedLightingPriorityModifierMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CBakedLightingPriorityModifierMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CBakedLightingPriorityModifierMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    EntityGOC()->GetArea()->BakedLightingManager().SetBakedLightingContextPriority(
        Properties< SLdrBakedLightingPriorityModifierMP1 >().x8_);
  }
}

void CBakedLightingPriorityModifierMP1GOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (IsReallyActive()) {
    EntityGOC()->GetArea()->BakedLightingManager().SetBakedLightingContextPriority(
        Properties< SLdrBakedLightingPriorityModifierMP1 >().x8_);
  }
}

COMPONENT_CONSTRUCT(CBakedLightingPriorityModifierMP1GOC)
COMPONENT_SIZE(CBakedLightingPriorityModifierMP1GOC)
