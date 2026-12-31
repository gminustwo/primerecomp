#include "MetroidPrime/Components/CElectricBeamProjectileMP1RuntimeGOC.hpp"

#include "MetroidPrime/NUtilMP1GOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrElectricBeamProjectileMP1Runtime.hpp"

MP1GOC_PROPERTIES(CElectricBeamProjectileMP1RuntimeGOC, SLdrElectricBeamProjectileMP1Runtime);

COMPONENT_CASTS_SOURCE(CElectricBeamProjectileMP1RuntimeGOC, 0x82980e58)

CElectricBeamProjectileMP1RuntimeGOC::CElectricBeamProjectileMP1RuntimeGOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CElectricBeamProjectileMP1RuntimeGOC::~CElectricBeamProjectileMP1RuntimeGOC() {}

COMPONENT_TYPE_SOURCE(CElectricBeamProjectileMP1RuntimeGOC, 0x82980e58)

void CElectricBeamProjectileMP1RuntimeGOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  mEntity->SetOwnerGOC(*this);
}

void CElectricBeamProjectileMP1RuntimeGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

NScriptMsg::EScriptAction CElectricBeamProjectileMP1RuntimeGOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
}

EScriptObjectMessage CElectricBeamProjectileMP1RuntimeGOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
}

NScriptMsg::EScriptEvent CElectricBeamProjectileMP1RuntimeGOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
}

EScriptObjectState CElectricBeamProjectileMP1RuntimeGOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
}

bool CElectricBeamProjectileMP1RuntimeGOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::CanTranslateScriptStateToEvent(state);
}

void CElectricBeamProjectileMP1RuntimeGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  mEntity.clear();
  SetEntityMP1(nullptr);
}

TUniqueId CElectricBeamProjectileMP1RuntimeGOC::CreateElectricBeamProjectileGameObject(
    CStateManager& mgr, const TToken< CWeaponDescription >& desc, EWeaponType type, const CElectricBeamInfoMP1& beam,
    const CTransform4f& xf, EMaterialTypesMP1 excludeMaterial, const CDamageInfoMP1& damage, TUniqueId owner,
    TAreaId areaId, uint attribs) {
  CElectricBeamProjectileMP1RuntimeGOC* const component =
      NUtilMP1GOC::CreateMP1GOC< CElectricBeamProjectileMP1RuntimeGOC >(mgr, false, areaId, NUtilMP1GOC::TConnections());
  const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(areaId);
  component->mEntity.emplace(mgr, CEntityInfoMP1(nullptr, kSOT_Unknown), desc, *area, area->GetAssetId(), type, beam,
                             xf, excludeMaterial, damage, owner, attribs);
  NUtilMP1GOC::CreateEntityGOC(mgr, component->GetInstanceData().mEditorId, component->GetUniqueId(), areaId, false, xf,
                               NUtilMP1GOC::TConnections());
  return component->GetUniqueId();
}

COMPONENT_CONSTRUCT(CElectricBeamProjectileMP1RuntimeGOC)
COMPONENT_SIZE(CElectricBeamProjectileMP1RuntimeGOC)
