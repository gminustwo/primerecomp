#include "MetroidPrime/Components/CFlaahgraProjectileMP1RuntimeGOC.hpp"

#include "MetroidPrime/NUtilMP1GOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFlaahgraProjectileMP1Runtime.hpp"

MP1GOC_PROPERTIES(CFlaahgraProjectileMP1RuntimeGOC, SLdrFlaahgraProjectileMP1Runtime);

COMPONENT_CASTS_SOURCE(CFlaahgraProjectileMP1RuntimeGOC, 0xfffba0c)

CFlaahgraProjectileMP1RuntimeGOC::CFlaahgraProjectileMP1RuntimeGOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CFlaahgraProjectileMP1RuntimeGOC::~CFlaahgraProjectileMP1RuntimeGOC() {}

COMPONENT_TYPE_SOURCE(CFlaahgraProjectileMP1RuntimeGOC, 0xfffba0c)

void CFlaahgraProjectileMP1RuntimeGOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  mEntity->SetOwnerGOC(*this);
}

void CFlaahgraProjectileMP1RuntimeGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

NScriptMsg::EScriptAction CFlaahgraProjectileMP1RuntimeGOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
}

EScriptObjectMessage CFlaahgraProjectileMP1RuntimeGOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
}

NScriptMsg::EScriptEvent CFlaahgraProjectileMP1RuntimeGOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
}

EScriptObjectState CFlaahgraProjectileMP1RuntimeGOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
}

bool CFlaahgraProjectileMP1RuntimeGOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::CanTranslateScriptStateToEvent(state);
}

void CFlaahgraProjectileMP1RuntimeGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  mEntity.clear();
  SetEntityMP1(nullptr);
}

TUniqueId CFlaahgraProjectileMP1RuntimeGOC::CreateFlaahgraProjectileMP1GameObject(
    bool active, CStateManager& mgr, bool projectileActive, const TToken< CWeaponDescription >& desc,
    const CTransform4f& xf, const CDamageInfoMP1& damage, TUniqueId owner, TAreaId areaId) {
  CFlaahgraProjectileMP1RuntimeGOC* const component =
      NUtilMP1GOC::CreateMP1GOC< CFlaahgraProjectileMP1RuntimeGOC >(mgr, active, areaId, NUtilMP1GOC::TConnections());
  const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(areaId);
  component->mEntity.emplace(mgr, CEntityInfoMP1(nullptr, kSOT_Unknown), projectileActive, desc, *area, xf, damage,
                             owner);
  NUtilMP1GOC::CreateEntityGOC(mgr, component->GetInstanceData().mEditorId, component->GetUniqueId(), areaId, active,
                               xf, NUtilMP1GOC::TConnections());
  return component->GetUniqueId();
}

COMPONENT_CONSTRUCT(CFlaahgraProjectileMP1RuntimeGOC)
COMPONENT_SIZE(CFlaahgraProjectileMP1RuntimeGOC)
