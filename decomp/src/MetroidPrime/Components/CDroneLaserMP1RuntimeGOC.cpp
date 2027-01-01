#include "MetroidPrime/Components/CDroneLaserMP1RuntimeGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NUtilMP1GOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDroneLaserMP1Runtime.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

MP1GOC_PROPERTIES(CDroneLaserMP1RuntimeGOC, SLdrDroneLaserMP1Runtime);

COMPONENT_CASTS_SOURCE(CDroneLaserMP1RuntimeGOC, 0xd39988c0)

CDroneLaserMP1RuntimeGOC::CDroneLaserMP1RuntimeGOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info), mParticleId(gkInvalidAssetId) {}

CDroneLaserMP1RuntimeGOC::~CDroneLaserMP1RuntimeGOC() {}

COMPONENT_TYPE_SOURCE(CDroneLaserMP1RuntimeGOC, 0xd39988c0)

void CDroneLaserMP1RuntimeGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

NScriptMsg::EScriptAction CDroneLaserMP1RuntimeGOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
}

EScriptObjectMessage CDroneLaserMP1RuntimeGOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
}

NScriptMsg::EScriptEvent CDroneLaserMP1RuntimeGOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
}

EScriptObjectState CDroneLaserMP1RuntimeGOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
}

bool CDroneLaserMP1RuntimeGOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::CanTranslateScriptStateToEvent(state);
}

void CDroneLaserMP1RuntimeGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  mEntity.clear();
  SetEntityMP1(nullptr);
}

void CDroneLaserMP1RuntimeGOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  mEntity.emplace(mgr, CEntityInfoMP1(this, EScriptObjectType(0xffff)), EntityGOC()->Placement().mTransform,
                  mParticleId);
}

TUniqueId CDroneLaserMP1RuntimeGOC::CreateDroneLaserGameObject(bool active, CStateManager& mgr, TAreaId area,
                                                               const CTransform4f& xf, CObjectId particle) {
  CDroneLaserMP1RuntimeGOC* const component =
      NUtilMP1GOC::CreateMP1GOC< CDroneLaserMP1RuntimeGOC >(mgr, active, area, NUtilMP1GOC::TConnections());
  component->mParticleId = particle;
  NUtilMP1GOC::CreateEntityGOC(mgr, component->GetInstanceData().mEditorId, component->GetUniqueId(), area, active, xf,
                               NUtilMP1GOC::TConnections());
  return component->GetUniqueId();
}

COMPONENT_CONSTRUCT(CDroneLaserMP1RuntimeGOC)
COMPONENT_SIZE(CDroneLaserMP1RuntimeGOC)
