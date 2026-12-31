#include "MetroidPrime/Components/CControlledPlatformMP1RuntimeGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NUtilMP1GOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrControlledPlatformMP1Runtime.hpp"

MP1GOC_PROPERTIES(CControlledPlatformMP1RuntimeGOC, SLdrControlledPlatformMP1Runtime);

COMPONENT_CASTS_SOURCE(CControlledPlatformMP1RuntimeGOC, 0xd909c936)

CControlledPlatformMP1RuntimeGOC::CControlledPlatformMP1RuntimeGOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info)
, mOwnerId(kInvalidUniqueId) {}

COMPONENT_TYPE_SOURCE(CControlledPlatformMP1RuntimeGOC, 0xd909c936)

void CControlledPlatformMP1RuntimeGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

NScriptMsg::EScriptAction CControlledPlatformMP1RuntimeGOC::TranslateScriptMessageToAction(EScriptObjectMessage msg,
                                                                                           bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
}

EScriptObjectMessage CControlledPlatformMP1RuntimeGOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action,
                                                                                      bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
}

NScriptMsg::EScriptEvent CControlledPlatformMP1RuntimeGOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
}

EScriptObjectState CControlledPlatformMP1RuntimeGOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
}

bool CControlledPlatformMP1RuntimeGOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::CanTranslateScriptStateToEvent(state);
}

void CControlledPlatformMP1RuntimeGOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  mEntity.emplace(CEntityInfoMP1(this, kSOT_Unknown), mOwnerId, EntityGOC()->GetTransform(), mBox, mCollision);
}

TUniqueId CControlledPlatformMP1RuntimeGOC::CreateControlledPlatformGameObject(
    bool active, CStateManager& mgr, TUniqueId owner, TAreaId area, const CTransform4f& xf, const CAABox& box,
    const rstl::optional_object< TLockedToken< COBBoxCollisionTree > >& collision) {
  CControlledPlatformMP1RuntimeGOC* const component =
      NUtilMP1GOC::CreateMP1GOC< CControlledPlatformMP1RuntimeGOC >(mgr, active, area, NUtilMP1GOC::TConnections());
  component->mOwnerId = owner;
  component->mBox = box;
  component->mCollision = collision;
  NUtilMP1GOC::CreateEntityGOC(mgr, component->GetInstanceData().mEditorId, component->GetUniqueId(), area, active, xf,
                               NUtilMP1GOC::TConnections());
  return component->GetUniqueId();
}

CControlledPlatformMP1RuntimeGOC::~CControlledPlatformMP1RuntimeGOC() {}

void CControlledPlatformMP1RuntimeGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  mEntity.clear();
  SetEntityMP1(nullptr);
}

COMPONENT_CONSTRUCT(CControlledPlatformMP1RuntimeGOC)
COMPONENT_SIZE(CControlledPlatformMP1RuntimeGOC)
