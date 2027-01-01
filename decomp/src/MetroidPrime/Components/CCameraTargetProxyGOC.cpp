#include "MetroidPrime/Components/CCameraTargetProxyGOC.hpp"

#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"

COMPONENT_CASTS_SOURCE(CCameraTargetProxyGOC, 0x2bc6608a)

CCameraTargetProxyGOC::CCameraTargetProxyGOC(SGOComponentInfo& info) : IProxyGOC(info) {}

CCameraTargetProxyGOC::~CCameraTargetProxyGOC() {}

COMPONENT_TYPE_SOURCE(CCameraTargetProxyGOC, 0x2bc6608a)

void CCameraTargetProxyGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  }
}

void CCameraTargetProxyGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

const CEntityGOC* CCameraTargetProxyGOC::GetRepresentativeEntity(const CStateManager& mgr) const {
  if (IsReallyActive()) {
    const CGameCamera* camera = mgr.DisplayManager()->GetCameraManager()->GetCurrentCamera(mgr);
    if (const ICameraTargetGOC* target = camera->GetWatchedObject(mgr)) {
      return target->EntityGOC();
    }
  }
  return nullptr;
}

CEntityGOC* CCameraTargetProxyGOC::RepresentativeEntity(CStateManager& mgr) {
  if (IsReallyActive()) {
    const CGameCamera* camera = mgr.DisplayManager()->GetCameraManager()->GetCurrentCamera(mgr);
    if (const ICameraTargetGOC* target = camera->GetWatchedObject(mgr)) {
      return target->EntityGOC();
    }
  }
  return nullptr;
}

void CCameraTargetProxyGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

COMPONENT_CONSTRUCT(CCameraTargetProxyGOC)
COMPONENT_SIZE(CCameraTargetProxyGOC)
