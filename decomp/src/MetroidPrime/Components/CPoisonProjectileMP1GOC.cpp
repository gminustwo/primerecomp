#include "MetroidPrime/Components/CPoisonProjectileMP1GOC.hpp"

#include "MetroidPrime/NUtilMP1GOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPoisonProjectileMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

MP1GOC_PROPERTIES(CPoisonProjectileMP1GOC, SLdrPoisonProjectileMP1);

COMPONENT_CASTS_SOURCE(CPoisonProjectileMP1GOC, 0x7cf4c8c0)

CPoisonProjectileMP1GOC::CPoisonProjectileMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CPoisonProjectileMP1GOC::~CPoisonProjectileMP1GOC() {}

COMPONENT_TYPE_SOURCE(CPoisonProjectileMP1GOC, 0x7cf4c8c0)

void CPoisonProjectileMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  mEntity->SetOwnerGOC(*this);
}

void CPoisonProjectileMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

NScriptMsg::EScriptAction CPoisonProjectileMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg,
                                                                                  bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
}

EScriptObjectMessage CPoisonProjectileMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action,
                                                                             bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
}

NScriptMsg::EScriptEvent CPoisonProjectileMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
}

EScriptObjectState CPoisonProjectileMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
}

bool CPoisonProjectileMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::CanTranslateScriptStateToEvent(state);
}

void CPoisonProjectileMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

TUniqueId CPoisonProjectileMP1GOC::CreatePoisonProjectileGameObject(
    bool active, CStateManager& mgr, TAreaId area, const TToken< CWeaponDescription >& weapon, EWeaponType type,
    const CTransform4f& xf, EMaterialTypesMP1 excludeMaterial, const CDamageInfoMP1& damage, TUniqueId owner,
    const CPoisonInfoMP1& poison, TUniqueId homingTarget, uint flags, const CVector3f& scale,
    const rstl::optional_object< TLockedToken< CGenDescription > >& visorParticle, CObjectId visorSfx, bool b) {
  CPoisonProjectileMP1GOC* const component =
      NUtilMP1GOC::CreateMP1GOC< CPoisonProjectileMP1GOC >(mgr, active, area, NUtilMP1GOC::TConnections());
  const rstl::ncrc_ptr< CGameArea > gameArea = mgr.AreaManager()->Area(area);
  component->mEntity.emplace(mgr, CEntityInfoMP1(nullptr, kSOT_Unknown), weapon, *gameArea, type, xf, excludeMaterial,
                             damage, owner, poison, homingTarget, flags, scale, visorParticle, visorSfx, b);
  NUtilMP1GOC::CreateEntityGOC(mgr, component->GetInstanceData().mEditorId, component->GetUniqueId(), area, active, xf,
                               NUtilMP1GOC::TConnections());
  return component->GetUniqueId();
}

COMPONENT_CONSTRUCT(CPoisonProjectileMP1GOC)
COMPONENT_SIZE(CPoisonProjectileMP1GOC)
