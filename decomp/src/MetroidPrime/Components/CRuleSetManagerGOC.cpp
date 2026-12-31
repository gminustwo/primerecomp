#include "MetroidPrime/Components/CRuleSetManagerGOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRuleSetManager.hpp"

COMPONENT_CASTS_SOURCE(CRuleSetManagerGOC, 0x3325a532)

COMPONENT_TYPE_SOURCE(CRuleSetManagerGOC, 0x3325a532)

COMPONENT_INTERFACE_SOURCE(CRuleSetManagerGOC, 0x3325a532)

void CRuleSetManagerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

CRuleSetManagerGOC::CRuleSetManagerGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mRuleSetData(rstl::rc_ptr< STypedefInterfaceProperties >(Properties< SLdrRuleSetManager >().x8_)) {}

CRuleSetManagerGOC::~CRuleSetManagerGOC() {}

inline void CRuleSetManagerGOC::SetCurrent(CStateManager& mgr) {
  mgr.GameData()->SetRuleSetManagerId(GetUniqueId());
}

inline void CRuleSetManagerGOC::RemoveCurrent(CStateManager& mgr) {
  CStateManagerGameData* data = mgr.GameData();
  if (data->GetRuleSetManagerId() == GetUniqueId()) {
    data->SetRuleSetManagerId(kInvalidUniqueId);
  }
}

void CRuleSetManagerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  RemoveCurrent(mgr);
}

void CRuleSetManagerGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (IsReallyActive()) {
    SetCurrent(mgr);
  } else {
    RemoveCurrent(mgr);
  }
}

void CRuleSetManagerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetCurrent(mgr);
  } else {
    RemoveCurrent(mgr);
  }
}

COMPONENT_CONSTRUCT(CRuleSetManagerGOC)
COMPONENT_SIZE(CRuleSetManagerGOC)
