#include "MetroidPrime/Components/CBouncyGrenadeMP1GOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/NUtilMP1GOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBouncyGrenadeMP1.hpp"

MP1GOC_PROPERTIES(CBouncyGrenadeMP1GOC, SLdrBouncyGrenadeMP1);

COMPONENT_CASTS_SOURCE(CBouncyGrenadeMP1GOC, 0xf800eff9)

CBouncyGrenadeMP1GOC::CBouncyGrenadeMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info)
, mModel(CModelDataMP1())
, mParentId(kInvalidUniqueId)
, mVelocity(0.f)
, mExplodePlayerDistance(0.f) {}

CBouncyGrenadeMP1GOC::~CBouncyGrenadeMP1GOC() {}

COMPONENT_TYPE_SOURCE(CBouncyGrenadeMP1GOC, 0xf800eff9)

void CBouncyGrenadeMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  mEntity.emplace(mgr, CEntityInfoMP1(this, kSOT_Unknown), EntityGOC()->Placement().mTransform, *mModel, mParams,
                  mParentId, mVelocity, mData, mExplodePlayerDistance);
}


void CBouncyGrenadeMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

NScriptMsg::EScriptAction CBouncyGrenadeMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
}

EScriptObjectMessage CBouncyGrenadeMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
}

NScriptMsg::EScriptEvent CBouncyGrenadeMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
}

EScriptObjectState CBouncyGrenadeMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
}

bool CBouncyGrenadeMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::CanTranslateScriptStateToEvent(state);
}

void CBouncyGrenadeMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  mModel.clear(); // the game's own mistake? The others clear the entity here.
  SetEntityMP1(nullptr);
}

void CBouncyGrenadeMP1GOC::CreateBouncyGrenade(bool active, CStateManager& mgr, TAreaId area, const CTransform4f& xf,
                                               const CModelDataMP1& model, const CActorParametersMP1& params,
                                               TUniqueId parentId, float velocity, const CBouncyGrenadeDataMP1& data,
                                               float explodePlayerDistance) {
  CBouncyGrenadeMP1GOC* const component =
      NUtilMP1GOC::CreateMP1GOC< CBouncyGrenadeMP1GOC >(mgr, active, area, NUtilMP1GOC::TConnections());
  component->mModel = model;
  component->mParams = params;
  component->mParentId = parentId;
  component->mVelocity = velocity;
  component->mData = data;
  component->mExplodePlayerDistance = explodePlayerDistance;
  NUtilMP1GOC::CreateEntityGOC(mgr, component->GetInstanceData().mEditorId, component->GetUniqueId(), area, active, xf,
                               NUtilMP1GOC::TConnections());
}

COMPONENT_CONSTRUCT(CBouncyGrenadeMP1GOC)
COMPONENT_SIZE(CBouncyGrenadeMP1GOC)
