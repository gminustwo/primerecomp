#include "MetroidPrime/Components/CDynamicControlScriptedRealDefinitionGOC.hpp"

#include "MetroidPrime/CPlayerControls.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDynamicControlScriptedRealDefinition.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealActionPayload.hpp"

COMPONENT_CASTS_SOURCE(CDynamicControlScriptedRealDefinitionGOC, 0x40f9629d)

CDynamicControlScriptedRealDefinitionGOC::CDynamicControlScriptedRealDefinitionGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mDefaultWasSet(false) {}

CDynamicControlScriptedRealDefinitionGOC::~CDynamicControlScriptedRealDefinitionGOC() {}

COMPONENT_TYPE_SOURCE(CDynamicControlScriptedRealDefinitionGOC, 0x40f9629d)

COMPONENT_INTERFACE_SOURCE(CDynamicControlScriptedRealDefinitionGOC, 0x40f9629d)

void CDynamicControlScriptedRealDefinitionGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x860b7761:
    OnAction_SetValue(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  }
}

void CDynamicControlScriptedRealDefinitionGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CDynamicControlScriptedRealDefinitionGOC::OnAction_SetValue(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload) {
  if (IsReallyActive()) {
    SetValue(mgr, payload.mValue);
  }
}

void CDynamicControlScriptedRealDefinitionGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  SetDefaultValueOnceIfActive(mgr);
}

void CDynamicControlScriptedRealDefinitionGOC::SetDefaultValueOnceIfActive(CStateManager& mgr) {
  if (!mDefaultWasSet && IsReallyActive()) {
    mDefaultWasSet = true;
    SetValue(mgr, Properties< SLdrDynamicControlScriptedRealDefinition >().xc_);
  }
}

void CDynamicControlScriptedRealDefinitionGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetDefaultValueOnceIfActive(mgr);
  }
}

void CDynamicControlScriptedRealDefinitionGOC::SetValue(CStateManager& mgr, float value) {
  CPlayerControls::SetScriptedRealForId(Properties< SLdrDynamicControlScriptedRealDefinition >().x8_, value);
}

COMPONENT_CONSTRUCT(CDynamicControlScriptedRealDefinitionGOC)
COMPONENT_SIZE(CDynamicControlScriptedRealDefinitionGOC)
