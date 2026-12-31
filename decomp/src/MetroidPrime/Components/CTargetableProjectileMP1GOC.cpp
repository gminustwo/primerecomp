#include "MetroidPrime/Components/CTargetableProjectileMP1GOC.hpp"

#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NUtilMP1GOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTargetableProjectileMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

MP1GOC_PROPERTIES(CTargetableProjectileMP1GOC, SLdrTargetableProjectileMP1);

COMPONENT_CASTS_SOURCE(CTargetableProjectileMP1GOC, 0xbcf96c94)

CTargetableProjectileMP1GOC::CTargetableProjectileMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CTargetableProjectileMP1GOC::~CTargetableProjectileMP1GOC() {}

COMPONENT_TYPE_SOURCE(CTargetableProjectileMP1GOC, 0xbcf96c94)

void CTargetableProjectileMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  mEntity->SetOwnerGOC(*this);
}

void CTargetableProjectileMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CTargetableProjectileMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  IMP1EntityBaseGOC::OnActivationStateChange(mgr, msg);
}

NScriptMsg::EScriptAction CTargetableProjectileMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
}

EScriptObjectMessage CTargetableProjectileMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
}

NScriptMsg::EScriptEvent CTargetableProjectileMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
}

EScriptObjectState CTargetableProjectileMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
}

bool CTargetableProjectileMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::CanTranslateScriptStateToEvent(state);
}

void CTargetableProjectileMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

COMPONENT_CONSTRUCT(CTargetableProjectileMP1GOC)
TUniqueId CTargetableProjectileMP1GOC::CreateTargetableProjectileGameObject(
    bool active, CStateManager& mgr, TAreaId areaId, const TToken< CWeaponDescription >& desc, EWeaponType type,
    const CTransform4f& xf, EMaterialTypesMP1 materials, const CDamageInfoMP1& damage, const CDamageInfoMP1& damage2,
    TUniqueId owner, const TToken< CWeaponDescription >& weapDesc, TUniqueId homingTarget, uint attribs,
    const rstl::optional_object< TLockedToken< CGenDescription > >& visorParticle, CObjectId visorSfx,
    bool sendCollideMsg) {
  CTargetableProjectileMP1GOC* const component =
      NUtilMP1GOC::CreateMP1GOC< CTargetableProjectileMP1GOC >(mgr, active, areaId, NUtilMP1GOC::TConnections());
  const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(areaId);
  component->mEntity.emplace(mgr, CEntityInfoMP1(nullptr, EScriptObjectType(0xffff)), desc, *area, type, xf, materials,
                             damage, damage2, owner, weapDesc, homingTarget, attribs, visorParticle, visorSfx,
                             sendCollideMsg);
  NUtilMP1GOC::CreateEntityGOC(mgr, component->GetInstanceData().mEditorId, component->GetUniqueId(), areaId, active,
                               xf, NUtilMP1GOC::TConnections());
  return component->GetUniqueId();
}

COMPONENT_SIZE(CTargetableProjectileMP1GOC)
