#include "MetroidPrime/Components/CElitePirateGrenadeLauncherMP1RuntimeGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/NUtilMP1GOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrElitePirateGrenadeLauncherMP1Runtime.hpp"

MP1GOC_PROPERTIES(CElitePirateGrenadeLauncherMP1RuntimeGOC, SLdrElitePirateGrenadeLauncherMP1Runtime);

COMPONENT_CASTS_SOURCE(CElitePirateGrenadeLauncherMP1RuntimeGOC, 0x27116d98)

CElitePirateGrenadeLauncherMP1RuntimeGOC::CElitePirateGrenadeLauncherMP1RuntimeGOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info)
, mAnimRes(gkInvalidAssetId, CScale3f(1.f, 1.f, 1.f), CAnimResMPT::skInvalidCharacter.GetString(),
           CAnimResMPT::skInvalidAnimation.GetString(), true)
, mHealth(0.f, 0.f)
, mVulnerability(kVN_Normal, kDT_None)
, mParentId(kInvalidUniqueId)
, mExplodePlayerDistance(0.f) {}

CElitePirateGrenadeLauncherMP1RuntimeGOC::~CElitePirateGrenadeLauncherMP1RuntimeGOC() {}

COMPONENT_TYPE_SOURCE(CElitePirateGrenadeLauncherMP1RuntimeGOC, 0x27116d98)

void CElitePirateGrenadeLauncherMP1RuntimeGOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const CModelDataMP1 model(mgr, *this, mAnimRes, CAnimDataMP1::ETransformMode(0),
                            CModelLightingDataMP1::FromParams(mParams));
  const CAABox bounds = model.GetBounds(EntityGOC()->Placement().mTransform.GetRotation());
  mEntity.emplace(mgr, CEntityInfoMP1(this, kSOT_Unknown), EntityGOC()->Placement().mTransform, model, bounds, mHealth,
                  mVulnerability, mParams, mParentId, mData, mExplodePlayerDistance);
}


void CElitePirateGrenadeLauncherMP1RuntimeGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

NScriptMsg::EScriptAction CElitePirateGrenadeLauncherMP1RuntimeGOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
}

EScriptObjectMessage CElitePirateGrenadeLauncherMP1RuntimeGOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
}

NScriptMsg::EScriptEvent CElitePirateGrenadeLauncherMP1RuntimeGOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
}

EScriptObjectState CElitePirateGrenadeLauncherMP1RuntimeGOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
}

bool CElitePirateGrenadeLauncherMP1RuntimeGOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::CanTranslateScriptStateToEvent(state);
}

void CElitePirateGrenadeLauncherMP1RuntimeGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  mEntity.clear();
  SetEntityMP1(nullptr);
}

TUniqueId CElitePirateGrenadeLauncherMP1RuntimeGOC::CreateElitePirateGrenadeLauncherGameObject(
    bool active, CStateManager& mgr, TAreaId area, const CTransform4f& xf, const CAnimResMPT& animRes,
    const CHealthInfoMP1& health, const CDamageVulnerabilityMP1& vulnerability, const CActorParametersMP1& params,
    TUniqueId parentId, const CEPGrenadeLauncherDataMP1& data, float explodePlayerDistance) {
  CElitePirateGrenadeLauncherMP1RuntimeGOC* const component =
      NUtilMP1GOC::CreateMP1GOC< CElitePirateGrenadeLauncherMP1RuntimeGOC >(mgr, active, area,
                                                                            NUtilMP1GOC::TConnections());
  component->mAnimRes = animRes;
  component->mHealth = health;
  component->mVulnerability = vulnerability;
  component->mParams = params;
  component->mParentId = parentId;
  component->mData = data;
  component->mExplodePlayerDistance = explodePlayerDistance;
  NUtilMP1GOC::CreateEntityGOC(mgr, component->GetInstanceData().mEditorId, component->GetUniqueId(), area, active, xf,
                               NUtilMP1GOC::TConnections());
  return component->GetUniqueId();
}

COMPONENT_CONSTRUCT(CElitePirateGrenadeLauncherMP1RuntimeGOC)
COMPONENT_SIZE(CElitePirateGrenadeLauncherMP1RuntimeGOC)
