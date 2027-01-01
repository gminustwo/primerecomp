#include "MetroidPrime/Components/CGrapplePointMP1RuntimeGOC.hpp"

#include "MetroidPrime/NUtilMP1GOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGrapplePointMP1Runtime.hpp"

MP1GOC_PROPERTIES(CGrapplePointMP1RuntimeGOC, SLdrGrapplePointMP1Runtime);

COMPONENT_CASTS_SOURCE(CGrapplePointMP1RuntimeGOC, 0x5048d44f)

CGrapplePointMP1RuntimeGOC::CGrapplePointMP1RuntimeGOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CGrapplePointMP1RuntimeGOC::~CGrapplePointMP1RuntimeGOC() {}

COMPONENT_TYPE_SOURCE(CGrapplePointMP1RuntimeGOC, 0x5048d44f)

void CGrapplePointMP1RuntimeGOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  mEntity->SetOwnerGOC(*this);
}

void CGrapplePointMP1RuntimeGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

NScriptMsg::EScriptAction CGrapplePointMP1RuntimeGOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
}

EScriptObjectMessage CGrapplePointMP1RuntimeGOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
}

NScriptMsg::EScriptEvent CGrapplePointMP1RuntimeGOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
}

EScriptObjectState CGrapplePointMP1RuntimeGOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
}

bool CGrapplePointMP1RuntimeGOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::CanTranslateScriptStateToEvent(state);
}

void CGrapplePointMP1RuntimeGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  mEntity.clear();
  SetEntityMP1(nullptr);
}

TUniqueId CGrapplePointMP1RuntimeGOC::CreateGrapplePointGameObject(bool active, CStateManager& mgr, const CTransform4f& xf,
                                                                   const CGrappleParametersMP1& params, TAreaId area) {
  CGrapplePointMP1RuntimeGOC* const component =
      NUtilMP1GOC::CreateMP1GOC< CGrapplePointMP1RuntimeGOC >(mgr, active, area, NUtilMP1GOC::TConnections());
  component->mEntity.emplace(CEntityInfoMP1(nullptr, kSOT_Unknown), xf, params);
  NUtilMP1GOC::CreateEntityGOC(mgr, component->GetInstanceData().mEditorId, component->GetUniqueId(), area, active, xf,
                               NUtilMP1GOC::TConnections());
  return component->GetUniqueId();
}

COMPONENT_CONSTRUCT(CGrapplePointMP1RuntimeGOC)
COMPONENT_SIZE(CGrapplePointMP1RuntimeGOC)
