#include "MetroidPrime/Components/CDamageEffectMP1GOC.hpp"

#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NUtilMP1GOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDamageEffectMP1.hpp"

MP1GOC_PROPERTIES(CDamageEffectMP1GOC, SLdrDamageEffectMP1);

COMPONENT_CASTS_SOURCE(CDamageEffectMP1GOC, 0xdaf49ad2)

CDamageEffectMP1GOC::CDamageEffectMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CDamageEffectMP1GOC::~CDamageEffectMP1GOC() {}

COMPONENT_TYPE_SOURCE(CDamageEffectMP1GOC, 0xdaf49ad2)

void CDamageEffectMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  mEntity->SetOwnerGOC(*this);
}

void CDamageEffectMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CDamageEffectMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  IMP1EntityBaseGOC::OnActivationStateChange(mgr, msg);
}

NScriptMsg::EScriptAction CDamageEffectMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
}

EScriptObjectMessage CDamageEffectMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
}

NScriptMsg::EScriptEvent CDamageEffectMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
}

EScriptObjectState CDamageEffectMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
}

bool CDamageEffectMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::CanTranslateScriptStateToEvent(state);
}

void CDamageEffectMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

TUniqueId CDamageEffectMP1GOC::CreateDamageEffectGameObject(
    CStateManager& mgr, const TToken< CGenDescription >& effect, const CMayaSpline& spline, TUniqueId owner,
    TAreaId areaId, const CTransform4f& xf, const CDamageInfoMP1& damage, const CAABox& box, float timeScale,
    const CVector3f& scale, bool visorSteam, float visorAlpha, CObjectId visorEffect, float visorFadeIn,
    float visorFadeOut, bool inCombat, bool inThermal, bool inXRay) {
  CDamageEffectMP1GOC* const component =
      NUtilMP1GOC::CreateMP1GOC< CDamageEffectMP1GOC >(mgr, true, areaId, NUtilMP1GOC::TConnections());
  const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(areaId);
  component->mEntity.emplace(mgr, effect, spline, *area, CEntityInfoMP1(nullptr, kSOT_Unknown), owner, xf, damage, box,
                             timeScale, scale, visorSteam, visorAlpha, visorEffect, visorFadeIn, visorFadeOut, inCombat,
                             inThermal, inXRay);
  NUtilMP1GOC::CreateEntityGOC(mgr, component->GetInstanceData().mEditorId, component->GetUniqueId(), areaId, true, xf,
                               NUtilMP1GOC::TConnections());
  return component->GetUniqueId();
}

COMPONENT_CONSTRUCT(CDamageEffectMP1GOC)
COMPONENT_SIZE(CDamageEffectMP1GOC)
