#include "MetroidPrime/Components/CPlasmaProjectileMP1GOC.hpp"

#include "MetroidPrime/NUtilMP1GOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPlasmaProjectileMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

MP1GOC_PROPERTIES(CPlasmaProjectileMP1GOC, SLdrPlasmaProjectileMP1);

COMPONENT_CASTS_SOURCE(CPlasmaProjectileMP1GOC, 0xf5ce0e14)

CPlasmaProjectileMP1GOC::CPlasmaProjectileMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CPlasmaProjectileMP1GOC::~CPlasmaProjectileMP1GOC() {}

COMPONENT_TYPE_SOURCE(CPlasmaProjectileMP1GOC, 0xf5ce0e14)

void CPlasmaProjectileMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  mEntity->SetOwnerGOC(*this);
}

void CPlasmaProjectileMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CPlasmaProjectileMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  IMP1EntityBaseGOC::OnActivationStateChange(mgr, msg);
}

NScriptMsg::EScriptAction CPlasmaProjectileMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg,
                                                                                  bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
}

EScriptObjectMessage CPlasmaProjectileMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action,
                                                                             bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
}

NScriptMsg::EScriptEvent CPlasmaProjectileMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
}

EScriptObjectState CPlasmaProjectileMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
}

bool CPlasmaProjectileMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::CanTranslateScriptStateToEvent(state);
}

void CPlasmaProjectileMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

TUniqueId CPlasmaProjectileMP1GOC::CreatePlasmaProjectileGameObject(
    CStateManager& mgr, const TToken< CWeaponDescription >& weapon, const rstl::string& name, EWeaponType type,
    const CBeamInfoMP1& beamInfo, const CTransform4f& xf, EMaterialTypesMP1 excludeMaterial,
    const CDamageInfoMP1& damage, TUniqueId owner, TAreaId area, const CWeaponAssetInfoMP1& assetInfo,
    const CObjectId& id, const CGuid& guid, bool b, uint flags,
    NPlasmaProjectileMP1::ERenderMotionBlurWithBeamOverride motionBlur) {
  CPlasmaProjectileMP1GOC* const component =
      NUtilMP1GOC::CreateMP1GOC< CPlasmaProjectileMP1GOC >(mgr, false, area, NUtilMP1GOC::TConnections());
  const rstl::ncrc_ptr< CGameArea > gameArea = mgr.AreaManager()->Area(area);
  component->mEntity.emplace(mgr, CEntityInfoMP1(nullptr, kSOT_Unknown), weapon, *gameArea, gameArea->GetAssetId(),
                             name, type, beamInfo, xf, excludeMaterial, damage, owner, assetInfo, id, guid, b, flags,
                             motionBlur);
  NUtilMP1GOC::CreateEntityGOC(mgr, component->GetInstanceData().mEditorId, component->GetUniqueId(), area, false, xf,
                               NUtilMP1GOC::TConnections());
  return component->GetUniqueId();
}

COMPONENT_CONSTRUCT(CPlasmaProjectileMP1GOC)
COMPONENT_SIZE(CPlasmaProjectileMP1GOC)
