#include "MetroidPrime/Components/CCameraPredictivePitchHintGOC.hpp"

#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"

COMPONENT_CASTS_SOURCE(CCameraPredictivePitchHintGOC, 0x514043dd)

CCameraPredictivePitchHintGOC::CCameraPredictivePitchHintGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CCameraPredictivePitchHintGOC::~CCameraPredictivePitchHintGOC() {}

COMPONENT_TYPE_SOURCE(CCameraPredictivePitchHintGOC, 0x514043dd)

COMPONENT_INTERFACE_SOURCE(CCameraPredictivePitchHintGOC, 0x514043dd)

void CCameraPredictivePitchHintGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CCameraPredictivePitchHintGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (IsReallyActive()) {
    mgr.DisplayManager()->CameraManager()->AddPredictivePitchHint(*this);
  }
}

void CCameraPredictivePitchHintGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  CCameraManager* cameras = mgr.DisplayManager()->CameraManager();
  if (IsReallyActive()) {
    cameras->AddPredictivePitchHint(*this);
  } else {
    cameras->RemovePredictivePitchHint(*this);
  }
}

void CCameraPredictivePitchHintGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mgr.DisplayManager()->CameraManager()->RemovePredictivePitchHint(*this);
}

COMPONENT_CONSTRUCT(CCameraPredictivePitchHintGOC)
COMPONENT_SIZE(CCameraPredictivePitchHintGOC)
