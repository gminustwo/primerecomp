#include "MetroidPrime/Components/CFlaahgraRendererMP1RuntimeGOC.hpp"

#include "MetroidPrime/NUtilMP1GOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFlaahgraRendererMP1Runtime.hpp"

MP1GOC_PROPERTIES(CFlaahgraRendererMP1RuntimeGOC, SLdrFlaahgraRendererMP1Runtime);

COMPONENT_CASTS_SOURCE(CFlaahgraRendererMP1RuntimeGOC, 0xdb9430c7)

CFlaahgraRendererMP1RuntimeGOC::CFlaahgraRendererMP1RuntimeGOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CFlaahgraRendererMP1RuntimeGOC::~CFlaahgraRendererMP1RuntimeGOC() {}

COMPONENT_TYPE_SOURCE(CFlaahgraRendererMP1RuntimeGOC, 0xdb9430c7)

void CFlaahgraRendererMP1RuntimeGOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  mEntity->SetOwnerGOC(*this);
}

void CFlaahgraRendererMP1RuntimeGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

NScriptMsg::EScriptAction CFlaahgraRendererMP1RuntimeGOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
}

EScriptObjectMessage CFlaahgraRendererMP1RuntimeGOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
}

NScriptMsg::EScriptEvent CFlaahgraRendererMP1RuntimeGOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
}

EScriptObjectState CFlaahgraRendererMP1RuntimeGOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
}

bool CFlaahgraRendererMP1RuntimeGOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::CanTranslateScriptStateToEvent(state);
}

void CFlaahgraRendererMP1RuntimeGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  mEntity.clear();
  SetEntityMP1(nullptr);
}

TUniqueId CFlaahgraRendererMP1RuntimeGOC::CreateFlaahgraRendererMP1GameObject(bool active, CStateManager& mgr,
                                                                              TUniqueId owner, TAreaId areaId,
                                                                              const CTransform4f& xf) {
  CFlaahgraRendererMP1RuntimeGOC* const component =
      NUtilMP1GOC::CreateMP1GOC< CFlaahgraRendererMP1RuntimeGOC >(mgr, active, areaId, NUtilMP1GOC::TConnections());
  component->mEntity.emplace(CEntityInfoMP1(nullptr, kSOT_Unknown), owner, xf);
  NUtilMP1GOC::CreateEntityGOC(mgr, component->GetInstanceData().mEditorId, component->GetUniqueId(), areaId, active,
                               xf, NUtilMP1GOC::TConnections());
  return component->GetUniqueId();
}

COMPONENT_CONSTRUCT(CFlaahgraRendererMP1RuntimeGOC)
COMPONENT_SIZE(CFlaahgraRendererMP1RuntimeGOC)
