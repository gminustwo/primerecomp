#include "MetroidPrime/Components/CCameraProxyGOC.hpp"

#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"

COMPONENT_CASTS_SOURCE(CCameraProxyGOC, 0x5e3f39ee)

CCameraProxyGOC::CCameraProxyGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {}

CCameraProxyGOC::~CCameraProxyGOC() {}

COMPONENT_TYPE_SOURCE(CCameraProxyGOC, 0x5e3f39ee)

COMPONENT_INTERFACE_SOURCE(CCameraProxyGOC, 0x5e3f39ee)

void CCameraProxyGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CCameraProxyGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CCameraProxyGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CCameraProxyGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  EntityGOC()->SetIsProxy();
}

const CEntityGOC* CCameraProxyGOC::GetUnderlyingEntityGOC(const CStateManager& mgr) const {
  if (!IsReallyActive()) {
    return nullptr;
  }
  return mgr.DisplayManager()->GetCameraManager()->GetCurrentCamera(mgr);
}

COMPONENT_CONSTRUCT(CCameraProxyGOC)
COMPONENT_SIZE(CCameraProxyGOC)
