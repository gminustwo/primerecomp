#include "MetroidPrime/Components/CPerformanceGroupControllerGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPerformanceGroupController.hpp"

COMPONENT_CASTS_SOURCE(CPerformanceGroupControllerGOC, 0xccad4bd9)

CPerformanceGroupControllerGOC::CPerformanceGroupControllerGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mOn(false) {}

CPerformanceGroupControllerGOC::~CPerformanceGroupControllerGOC() {}

COMPONENT_TYPE_SOURCE(CPerformanceGroupControllerGOC, 0xccad4bd9)

COMPONENT_INTERFACE_SOURCE(CPerformanceGroupControllerGOC, 0xccad4bd9)

void CPerformanceGroupControllerGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
}

void CPerformanceGroupControllerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x7da5c23d:
    OnAction_TurnOff(mgr, msg);
    break;
  case 0xb266d5c8:
    OnAction_TurnOn(mgr, msg);
    break;
  }
}

void CPerformanceGroupControllerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CPerformanceGroupControllerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  if (mOn) {
    EntityGOC()->GetArea()->TurnOffPerformanceGroups(mgr, Properties< SLdrPerformanceGroupController >().x8_);
  }
}

void CPerformanceGroupControllerGOC::OnAction_TurnOn(CStateManager& mgr, const CScriptMsg& msg) {
  EntityGOC()->GetArea()->TurnOnPerformanceGroups(mgr, Properties< SLdrPerformanceGroupController >().x8_);
  mOn = true;
}

void CPerformanceGroupControllerGOC::OnAction_TurnOff(CStateManager& mgr, const CScriptMsg& msg) {
  EntityGOC()->GetArea()->TurnOffPerformanceGroups(mgr, Properties< SLdrPerformanceGroupController >().x8_);
  mOn = false;
}

COMPONENT_CONSTRUCT(CPerformanceGroupControllerGOC)
COMPONENT_SIZE(CPerformanceGroupControllerGOC)
