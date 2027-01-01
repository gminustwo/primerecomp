#include "MetroidPrime/Components/CWaveBusterMP1GOC.hpp"

#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NGameArea.hpp"
#include "MetroidPrime/NUtilMP1GOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrWaveBusterMP1.hpp"

MP1GOC_PROPERTIES(CWaveBusterMP1GOC, SLdrWaveBusterMP1);

COMPONENT_CASTS_SOURCE(CWaveBusterMP1GOC, 0x7191e814)

CWaveBusterMP1GOC::CWaveBusterMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CWaveBusterMP1GOC::~CWaveBusterMP1GOC() {}

COMPONENT_TYPE_SOURCE(CWaveBusterMP1GOC, 0x7191e814)

void CWaveBusterMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  mEntity->SetOwnerGOC(*this);
}

void CWaveBusterMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CWaveBusterMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  IMP1EntityBaseGOC::OnActivationStateChange(mgr, msg);
}

NScriptMsg::EScriptAction CWaveBusterMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
}

EScriptObjectMessage CWaveBusterMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
}

NScriptMsg::EScriptEvent CWaveBusterMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
}

EScriptObjectState CWaveBusterMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
}

bool CWaveBusterMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::CanTranslateScriptStateToEvent(state);
}

void CWaveBusterMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

TUniqueId CWaveBusterMP1GOC::CreateWaveBusterGameObject(
    bool active, CStateManager& mgr, const TToken< CWeaponDescription >& desc, EWeaponType type,
    const CTransform4f& xf, EMaterialTypesMP1 excludeMaterial, const CDamageInfoMP1& damage, TUniqueId owner,
    TAreaId areaId, TUniqueId homingTarget, uint attribs) {
  CWaveBusterMP1GOC* const component =
      NUtilMP1GOC::CreateMP1GOC< CWaveBusterMP1GOC >(mgr, active, areaId, NUtilMP1GOC::TConnections());
  {
    const rstl::ncrc_ptr< const CGameArea > global =
        mgr.AreaManager()->GetLoadedAreaByAssetId(NGameArea::GetGlobalAreaAssetId(mgr.GetType()));
    const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(global->GetId());
    component->mEntity.emplace(mgr, CEntityInfoMP1(nullptr, kSOT_Unknown), desc, *area, type, xf, excludeMaterial,
                               damage, owner, homingTarget, attribs);
  }
  NUtilMP1GOC::CreateEntityGOC(mgr, component->GetInstanceData().mEditorId, component->GetUniqueId(), areaId, active,
                               xf, NUtilMP1GOC::TConnections());
  return component->GetUniqueId();
}

COMPONENT_CONSTRUCT(CWaveBusterMP1GOC)
COMPONENT_SIZE(CWaveBusterMP1GOC)
