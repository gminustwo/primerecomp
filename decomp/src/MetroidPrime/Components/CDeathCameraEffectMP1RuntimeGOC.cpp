#include "MetroidPrime/Components/CDeathCameraEffectMP1RuntimeGOC.hpp"

#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/NUtilMP1GOC.hpp"
#include "MetroidPrime/SGOComponentInfo.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDeathCameraEffectMP1Runtime.hpp"

MP1GOC_PROPERTIES(CDeathCameraEffectMP1RuntimeGOC, SLdrDeathCameraEffectMP1Runtime);

COMPONENT_CASTS_SOURCE(CDeathCameraEffectMP1RuntimeGOC, 0xdcf9614b)

CDeathCameraEffectMP1RuntimeGOC::CDeathCameraEffectMP1RuntimeGOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CDeathCameraEffectMP1RuntimeGOC::~CDeathCameraEffectMP1RuntimeGOC() {}

COMPONENT_TYPE_SOURCE(CDeathCameraEffectMP1RuntimeGOC, 0xdcf9614b)

void CDeathCameraEffectMP1RuntimeGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

NScriptMsg::EScriptAction CDeathCameraEffectMP1RuntimeGOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
}

EScriptObjectMessage CDeathCameraEffectMP1RuntimeGOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
}

NScriptMsg::EScriptEvent CDeathCameraEffectMP1RuntimeGOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
}

EScriptObjectState CDeathCameraEffectMP1RuntimeGOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
}

bool CDeathCameraEffectMP1RuntimeGOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::CanTranslateScriptStateToEvent(state);
}

void CDeathCameraEffectMP1RuntimeGOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  mEntity->SetOwnerGOC(*this);
}

void CDeathCameraEffectMP1RuntimeGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  mEntity.clear();
  SetEntityMP1(nullptr);
}

TUniqueId CDeathCameraEffectMP1RuntimeGOC::CreateDeathCameraEffectGameObject(bool active, CStateManager& mgr,
                                                                             TAreaId area) {
  CDeathCameraEffectMP1RuntimeGOC* const component =
      NUtilMP1GOC::CreateMP1GOC< CDeathCameraEffectMP1RuntimeGOC >(mgr, active, area, NUtilMP1GOC::TConnections());
  component->mEntity.emplace(CEntityInfoMP1(nullptr, kSOT_Unknown)); // Create() tells it who its owner is
  NUtilMP1GOC::CreateEntityGOC(mgr, component->GetInstanceData().mEditorId, component->GetUniqueId(), area, active,
                               CTransform4f::skIdentity, NUtilMP1GOC::TConnections());
  return component->GetUniqueId();
}

COMPONENT_CONSTRUCT(CDeathCameraEffectMP1RuntimeGOC)
COMPONENT_SIZE(CDeathCameraEffectMP1RuntimeGOC)
