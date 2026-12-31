#include "MetroidPrime/Components/CMissileTargetMP1GOC.hpp"

#include "MetroidPrime/NUtilMP1GOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMissileTargetMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

MP1GOC_PROPERTIES(CMissileTargetMP1GOC, SLdrMissileTargetMP1);

COMPONENT_CASTS_SOURCE(CMissileTargetMP1GOC, 0x1e3517fc)

CMissileTargetMP1GOC::CMissileTargetMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CMissileTargetMP1GOC::~CMissileTargetMP1GOC() {}

COMPONENT_TYPE_SOURCE(CMissileTargetMP1GOC, 0x1e3517fc)

void CMissileTargetMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

NScriptMsg::EScriptAction CMissileTargetMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
}

EScriptObjectMessage CMissileTargetMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action,
                                                                          bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
}

NScriptMsg::EScriptEvent CMissileTargetMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
}

EScriptObjectState CMissileTargetMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
}

bool CMissileTargetMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::CanTranslateScriptStateToEvent(state);
}

void CMissileTargetMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CMissileTargetMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  mEntity.emplace(CEntityInfoMP1(this, kSOT_Unknown));
}

TUniqueId CMissileTargetMP1GOC::CreateMissileTargetGameObject(CStateManager& mgr, TAreaId area) {
  CMissileTargetMP1GOC* const component =
      NUtilMP1GOC::CreateMP1GOC< CMissileTargetMP1GOC >(mgr, true, area, NUtilMP1GOC::TConnections());
  NUtilMP1GOC::CreateEntityGOC(mgr, component->GetInstanceData().mEditorId, component->GetUniqueId(), area, true,
                               CTransform4f::skIdentity, NUtilMP1GOC::TConnections());
  return component->GetUniqueId();
}

COMPONENT_CONSTRUCT(CMissileTargetMP1GOC)
COMPONENT_SIZE(CMissileTargetMP1GOC)
