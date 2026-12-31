#include "MetroidPrime/Components/CEnergyProjectileMP1GOC.hpp"

#include "MetroidPrime/NUtilMP1GOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrEnergyProjectileMP1.hpp"

MP1GOC_PROPERTIES(CEnergyProjectileMP1GOC, SLdrEnergyProjectileMP1);

COMPONENT_CASTS_SOURCE(CEnergyProjectileMP1GOC, 0x7003c6aa)

CEnergyProjectileMP1GOC::CEnergyProjectileMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CEnergyProjectileMP1GOC::~CEnergyProjectileMP1GOC() {}

COMPONENT_TYPE_SOURCE(CEnergyProjectileMP1GOC, 0x7003c6aa)

void CEnergyProjectileMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  mEntity->SetOwnerGOC(*this);
}

void CEnergyProjectileMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CEnergyProjectileMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  IMP1EntityBaseGOC::OnActivationStateChange(mgr, msg);
}

NScriptMsg::EScriptAction CEnergyProjectileMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
}

EScriptObjectMessage CEnergyProjectileMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
}

NScriptMsg::EScriptEvent CEnergyProjectileMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
}

EScriptObjectState CEnergyProjectileMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
}

bool CEnergyProjectileMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::CanTranslateScriptStateToEvent(state);
}

void CEnergyProjectileMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

TUniqueId CEnergyProjectileMP1GOC::CreateEnergyProjectileGameObject(
    bool active, CStateManager& mgr, const TToken< CWeaponDescription >& desc, EWeaponType type, const CTransform4f& xf,
    EMaterialTypesMP1 excludeMaterial, const CDamageInfoMP1& damage, TUniqueId owner, TAreaId area,
    TUniqueId homingTarget, uint attribs, bool underwater, const CVector3f& scale,
    const rstl::optional_object< TLockedToken< CGenDescription > >& visorParticle,
    const rstl::optional_object< TLockedToken< CParticleElectric2Description > >& visorElectric, CObjectId visorSfx,
    bool sendCollideMsg, float thermalHeat) {
  CEnergyProjectileMP1GOC* component =
      NUtilMP1GOC::CreateMP1GOC< CEnergyProjectileMP1GOC >(mgr, active, area, NUtilMP1GOC::TConnections());
  const rstl::ncrc_ptr< CGameArea > gameArea = mgr.AreaManager()->Area(area);
  component->mEntity.emplace(mgr, CEntityInfoMP1(nullptr, kSOT_Unknown), desc, *gameArea, type, xf,
                             excludeMaterial, damage, owner, homingTarget, attribs, underwater, scale, visorParticle,
                             visorElectric, visorSfx, sendCollideMsg, thermalHeat);
  NUtilMP1GOC::CreateEntityGOC(mgr, component->GetInstanceData().mEditorId, component->GetUniqueId(), area, active, xf,
                               NUtilMP1GOC::TConnections());
  return component->GetUniqueId();
}

COMPONENT_CONSTRUCT(CEnergyProjectileMP1GOC)
COMPONENT_SIZE(CEnergyProjectileMP1GOC)
