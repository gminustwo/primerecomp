#include "MetroidPrime/Components/CDestroyableRockMP1RuntimeGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/NUtilMP1GOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDestroyableRockMP1Runtime.hpp"

MP1GOC_PROPERTIES(CDestroyableRockMP1RuntimeGOC, SLdrDestroyableRockMP1Runtime);

COMPONENT_CASTS_SOURCE(CDestroyableRockMP1RuntimeGOC, 0x42020da4)

CDestroyableRockMP1RuntimeGOC::CDestroyableRockMP1RuntimeGOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info)
, mModel(CModelDataMP1())
, mMass(0.f)
, mHealth(0.f, 0.f)
, mVulnerability(CDamageVulnerabilityMP1::sNormalVulnerability)
, mStateMachine(gkInvalidAssetId)
, mPhazonModel(CModelDataMP1())
, mOnThardus(CDestroyableRockMP1::kOT_No) {}

CDestroyableRockMP1RuntimeGOC::~CDestroyableRockMP1RuntimeGOC() {}

COMPONENT_TYPE_SOURCE(CDestroyableRockMP1RuntimeGOC, 0x42020da4)

void CDestroyableRockMP1RuntimeGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

NScriptMsg::EScriptAction CDestroyableRockMP1RuntimeGOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
}

EScriptObjectMessage CDestroyableRockMP1RuntimeGOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
}

NScriptMsg::EScriptEvent CDestroyableRockMP1RuntimeGOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
}

EScriptObjectState CDestroyableRockMP1RuntimeGOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
}

bool CDestroyableRockMP1RuntimeGOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::CanTranslateScriptStateToEvent(state);
}

void CDestroyableRockMP1RuntimeGOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  mEntity.emplace(CEntityInfoMP1(this, kSOT_Unknown), EntityGOC()->Placement().mTransform, *mModel, mMass, mHealth,
                  mVulnerability, mMaterial, mStateMachine, mParams, *mPhazonModel, mOnThardus, mJoint);
}

TUniqueId CDestroyableRockMP1RuntimeGOC::CreateDestroyableRockGameObject(
    bool active, CStateManager& mgr, const rstl::string& joint, TAreaId areaId, const CTransform4f& xf,
    const CModelDataMP1& model, float mass, const CHealthInfoMP1& health,
    const CDamageVulnerabilityMP1& vulnerability, const CMaterialListMP1& material, CObjectId stateMachine,
    const CActorParametersMP1& params, const CModelDataMP1& phazonModel, CDestroyableRockMP1::EOnThardus onThardus) {
  CDestroyableRockMP1RuntimeGOC* const component =
      NUtilMP1GOC::CreateMP1GOC< CDestroyableRockMP1RuntimeGOC >(mgr, active, areaId, NUtilMP1GOC::TConnections());
  component->mModel = model;
  component->mMass = mass;
  component->mHealth = health;
  component->mVulnerability = vulnerability;
  component->mMaterial = material;
  component->mStateMachine = stateMachine;
  component->mParams = params;
  component->mPhazonModel = phazonModel;
  component->mOnThardus = onThardus;
  component->mJoint = joint;
  NUtilMP1GOC::CreateEntityGOC(mgr, component->GetInstanceData().mEditorId, component->GetUniqueId(), areaId, active,
                               xf, NUtilMP1GOC::TConnections());
  return component->GetUniqueId();
}

void CDestroyableRockMP1RuntimeGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  mEntity.clear();
  mPhazonModel.clear();
  SetEntityMP1(nullptr);
}

COMPONENT_CONSTRUCT(CDestroyableRockMP1RuntimeGOC)
COMPONENT_SIZE(CDestroyableRockMP1RuntimeGOC)
