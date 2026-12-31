#include "MetroidPrime/Components/CNewFlameThrowerMP1GOC.hpp"

#include "MetroidPrime/NUtilMP1GOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrNewFlameThrowerMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

MP1GOC_PROPERTIES(CNewFlameThrowerMP1GOC, SLdrNewFlameThrowerMP1);

COMPONENT_CASTS_SOURCE(CNewFlameThrowerMP1GOC, 0x2ca49de4)

CNewFlameThrowerMP1GOC::CNewFlameThrowerMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CNewFlameThrowerMP1GOC::~CNewFlameThrowerMP1GOC() {}

COMPONENT_TYPE_SOURCE(CNewFlameThrowerMP1GOC, 0x2ca49de4)

void CNewFlameThrowerMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  mEntity->SetOwnerGOC(*this);
}

void CNewFlameThrowerMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CNewFlameThrowerMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  IMP1EntityBaseGOC::OnActivationStateChange(mgr, msg);
}

NScriptMsg::EScriptAction CNewFlameThrowerMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg,
                                                                                 bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
}

EScriptObjectMessage CNewFlameThrowerMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action,
                                                                            bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
}

NScriptMsg::EScriptEvent CNewFlameThrowerMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
}

EScriptObjectState CNewFlameThrowerMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
}

bool CNewFlameThrowerMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::CanTranslateScriptStateToEvent(state);
}

void CNewFlameThrowerMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

TUniqueId CNewFlameThrowerMP1GOC::CreateNewFlameThrowerGameObject(
    CStateManager& mgr, const TToken< CWeaponDescription >& weapon, const rstl::string& name, EWeaponType type,
    const CWeaponAssetInfoMP1& assetInfo, const CTransform4f& xf, EMaterialTypesMP1 excludeMaterial,
    const CDamageInfoMP1& damage, TUniqueId owner, TAreaId area, uint flags) {
  CNewFlameThrowerMP1GOC* const component =
      NUtilMP1GOC::CreateMP1GOC< CNewFlameThrowerMP1GOC >(mgr, false, area, NUtilMP1GOC::TConnections());
  {
    const rstl::ncrc_ptr< CGameArea > gameArea = mgr.AreaManager()->Area(area);
    component->mEntity.emplace(mgr, CEntityInfoMP1(nullptr, kSOT_Unknown), weapon, *gameArea, gameArea->GetAssetId(),
                               name, type, assetInfo, xf, excludeMaterial, damage, owner, flags);
  }
  NUtilMP1GOC::CreateEntityGOC(mgr, component->GetInstanceData().mEditorId, component->GetUniqueId(), area, false, xf,
                               NUtilMP1GOC::TConnections());
  return component->GetUniqueId();
}

COMPONENT_CONSTRUCT(CNewFlameThrowerMP1GOC)
COMPONENT_SIZE(CNewFlameThrowerMP1GOC)
