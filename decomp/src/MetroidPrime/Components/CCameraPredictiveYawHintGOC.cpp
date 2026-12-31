#include "MetroidPrime/Components/CCameraPredictiveYawHintGOC.hpp"

#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "libm.h"

COMPONENT_CASTS_SOURCE(CCameraPredictiveYawHintGOC, 0x322f85e1)

CCameraPredictiveYawHintGOC::CCameraPredictiveYawHintGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CCameraPredictiveYawHintGOC::~CCameraPredictiveYawHintGOC() {}

COMPONENT_TYPE_SOURCE(CCameraPredictiveYawHintGOC, 0x322f85e1)

COMPONENT_INTERFACE_SOURCE(CCameraPredictiveYawHintGOC, 0x322f85e1)

void CCameraPredictiveYawHintGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CCameraPredictiveYawHintGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (IsReallyActive()) {
    mgr.DisplayManager()->CameraManager()->AddPredictiveYawHint(*this);
  }
}

void CCameraPredictiveYawHintGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  CCameraManager* cameras = mgr.DisplayManager()->CameraManager();
  if (IsReallyActive()) {
    cameras->AddPredictiveYawHint(*this);
  } else {
    cameras->RemovePredictiveYawHint(*this);
  }
}

void CCameraPredictiveYawHintGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mgr.DisplayManager()->CameraManager()->RemovePredictiveYawHint(*this);
}

CAbsAngle CCameraPredictiveYawHintGOC::GetYaw() const {
  const CTransform4f& xf = EntityGOC()->Placement().mTransform;
  return CAbsAngle::FromRadians(float(atan2(xf.Get(0, 2), xf.Get(2, 2))));
}

COMPONENT_CONSTRUCT(CCameraPredictiveYawHintGOC)
COMPONENT_SIZE(CCameraPredictiveYawHintGOC)
