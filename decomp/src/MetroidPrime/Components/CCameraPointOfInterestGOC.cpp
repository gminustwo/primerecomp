#include "MetroidPrime/Components/CCameraPointOfInterestGOC.hpp"

#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"

COMPONENT_CASTS_SOURCE(CCameraPointOfInterestGOC, 0xc16b7565)

CCameraPointOfInterestGOC::CCameraPointOfInterestGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CCameraPointOfInterestGOC::~CCameraPointOfInterestGOC() {}

COMPONENT_TYPE_SOURCE(CCameraPointOfInterestGOC, 0xc16b7565)

COMPONENT_INTERFACE_SOURCE(CCameraPointOfInterestGOC, 0xc16b7565)

void CCameraPointOfInterestGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CCameraPointOfInterestGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (IsReallyActive()) {
    mgr.DisplayManager()->CameraManager()->AddPointOfInterest(*this);
  }
}

void CCameraPointOfInterestGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  CCameraManager* cameras = mgr.DisplayManager()->CameraManager();
  if (IsReallyActive()) {
    cameras->AddPointOfInterest(*this);
  } else {
    cameras->RemovePointOfInterest(*this);
  }
}

void CCameraPointOfInterestGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mgr.DisplayManager()->CameraManager()->RemovePointOfInterest(*this);
}

COMPONENT_CONSTRUCT(CCameraPointOfInterestGOC)
COMPONENT_SIZE(CCameraPointOfInterestGOC)
