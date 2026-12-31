#include "MetroidPrime/Components/CFlameThrowerMP1GOC.hpp"

#include "MetroidPrime/NUtilMP1GOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFlameThrowerMP1.hpp"

MP1GOC_PROPERTIES(CFlameThrowerMP1GOC, SLdrFlameThrowerMP1);

COMPONENT_CASTS_SOURCE(CFlameThrowerMP1GOC, 0x618b3777)

CFlameThrowerMP1GOC::CFlameThrowerMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CFlameThrowerMP1GOC::~CFlameThrowerMP1GOC() {}

COMPONENT_TYPE_SOURCE(CFlameThrowerMP1GOC, 0x618b3777)

void CFlameThrowerMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  mEntity->SetOwnerGOC(*this);
}

void CFlameThrowerMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CFlameThrowerMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  IMP1EntityBaseGOC::OnActivationStateChange(mgr, msg);
}

NScriptMsg::EScriptAction CFlameThrowerMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
}

EScriptObjectMessage CFlameThrowerMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
}

NScriptMsg::EScriptEvent CFlameThrowerMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
}

EScriptObjectState CFlameThrowerMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
}

bool CFlameThrowerMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::CanTranslateScriptStateToEvent(state);
}

void CFlameThrowerMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

TUniqueId CFlameThrowerMP1GOC::CreateFlameThrowerGameObject(
    CStateManager& mgr, const TToken< CWeaponDescription >& desc, const rstl::string& name, EWeaponType type,
    const CFlameInfoMP1& flame, const CTransform4f& xf, EMaterialTypesMP1 excludeMaterial,
    const CDamageInfoMP1& damage, TUniqueId owner, TAreaId areaId, uint attribs, SPlayerFrozenStateDataShip1 frozen,
    float thermalHeat) {
  CFlameThrowerMP1GOC* const component =
      NUtilMP1GOC::CreateMP1GOC< CFlameThrowerMP1GOC >(mgr, false, areaId, NUtilMP1GOC::TConnections());
  {
    const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(areaId);
    component->mEntity.emplace(mgr, CEntityInfoMP1(nullptr, kSOT_Unknown), desc, *area, area->GetAssetId(), name, type,
                               flame, xf, excludeMaterial, damage, owner, attribs, frozen, thermalHeat);
  }
  NUtilMP1GOC::CreateEntityGOC(mgr, component->GetInstanceData().mEditorId, component->GetUniqueId(), areaId, true, xf,
                               NUtilMP1GOC::TConnections());
  return component->GetUniqueId();
}

COMPONENT_CONSTRUCT(CFlameThrowerMP1GOC)
COMPONENT_SIZE(CFlameThrowerMP1GOC)
