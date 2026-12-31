#include "MetroidPrime/Components/CEnvironmentVarModifierGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/ScriptLoader/SLdrEnvironmentVarModifier.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntActionPayload.hpp"

COMPONENT_CASTS_SOURCE(CEnvironmentVarModifierGOC, 0xf05bc9c3)

CEnvironmentVarModifierGOC::CEnvironmentVarModifierGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CEnvironmentVarModifierGOC::~CEnvironmentVarModifierGOC() {}

COMPONENT_TYPE_SOURCE(CEnvironmentVarModifierGOC, 0xf05bc9c3)

COMPONENT_INTERFACE_SOURCE(CEnvironmentVarModifierGOC, 0xf05bc9c3)

void CEnvironmentVarModifierGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x1e431630:
    OnAction_SubtractValueUsingPropertyDEPRECATED(mgr, msg);
    break;
  case 0x1f0bf742:
    OnAction_AddValue(mgr, msg, PayloadOf< SLdrIntActionPayload >(msg));
    break;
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
  case 0xd00fd1eb:
    OnAction_SetValueUsingPropertyDEPRECATED(mgr, msg);
    break;
  case 0xdd131cd6:
    OnAction_AddValueUsingPropertyDEPRECATED(mgr, msg);
    break;
  case 0xe39dfd33:
    OnAction_SubtractValue(mgr, msg, PayloadOf< SLdrIntActionPayload >(msg));
    break;
  case 0xf375af0f:
    OnAction_SetValue(mgr, msg, PayloadOf< SLdrIntActionPayload >(msg));
    break;
  }
}

void CEnvironmentVarModifierGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CEnvironmentVarModifierGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CEnvironmentVarModifierGOC::OnAction_SetValueUsingPropertyDEPRECATED(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    const SLdrEnvironmentVarModifier& properties = Properties< SLdrEnvironmentVarModifier >();
    EntityGOC()->GetArea()->SetEnvironmentVarValue(mgr, properties.x8_, properties.x18_, msg.GetOriginator());
  }
}

void CEnvironmentVarModifierGOC::OnAction_AddValueUsingPropertyDEPRECATED(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    const SLdrEnvironmentVarModifier& properties = Properties< SLdrEnvironmentVarModifier >();
    EntityGOC()->GetArea()->AddToEnvironmentVarValue(mgr, properties.x8_, properties.x18_, msg.GetOriginator());
  }
}

void CEnvironmentVarModifierGOC::OnAction_SubtractValueUsingPropertyDEPRECATED(CStateManager& mgr,
                                                                               const CScriptMsg& msg) {
  if (IsReallyActive()) {
    const SLdrEnvironmentVarModifier& properties = Properties< SLdrEnvironmentVarModifier >();
    EntityGOC()->GetArea()->AddToEnvironmentVarValue(mgr, properties.x8_, -properties.x18_, msg.GetOriginator());
  }
}

void CEnvironmentVarModifierGOC::OnAction_SetValue(CStateManager& mgr, const CScriptMsg& msg,
                                                   const SLdrIntActionPayload& payload) {
  if (IsReallyActive()) {
    EntityGOC()->GetArea()->SetEnvironmentVarValue(mgr, Properties< SLdrEnvironmentVarModifier >().x8_, payload.x8_,
                                                   msg.GetOriginator());
  }
}

void CEnvironmentVarModifierGOC::OnAction_AddValue(CStateManager& mgr, const CScriptMsg& msg,
                                                   const SLdrIntActionPayload& payload) {
  if (IsReallyActive()) {
    EntityGOC()->GetArea()->AddToEnvironmentVarValue(mgr, Properties< SLdrEnvironmentVarModifier >().x8_, payload.x8_,
                                                     msg.GetOriginator());
  }
}

void CEnvironmentVarModifierGOC::OnAction_SubtractValue(CStateManager& mgr, const CScriptMsg& msg,
                                                        const SLdrIntActionPayload& payload) {
  if (IsReallyActive()) {
    EntityGOC()->GetArea()->AddToEnvironmentVarValue(mgr, Properties< SLdrEnvironmentVarModifier >().x8_,
                                                     -payload.x8_, msg.GetOriginator());
  }
}

bool CEnvironmentVarModifierGOC::SetValue(CStateManager& mgr, int value) {
  if (!IsReallyActive()) {
    return false;
  }
  EntityGOC()->GetArea()->SetEnvironmentVarValue(mgr, Properties< SLdrEnvironmentVarModifier >().x8_, value,
                                                 NScriptMsg::SOriginator(EntityGOC()->GetUniqueId()));
  return true;
}

rstl::optional_object< int > CEnvironmentVarModifierGOC::GetValue(const CStateManager& mgr) const {
  return EntityGOC()->GetArea()->GetEnvironmentVarValue(mgr, Properties< SLdrEnvironmentVarModifier >().x8_);
}

COMPONENT_CONSTRUCT(CEnvironmentVarModifierGOC)
COMPONENT_SIZE(CEnvironmentVarModifierGOC)
