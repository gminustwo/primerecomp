#include "MetroidPrime/Components/CAnimationUserEventRouterGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/CRenderMethodAnim.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethod.hpp"

COMPONENT_CASTS_SOURCE(CAnimationUserEventRouterGOC, 0x917fd37d)

COMPONENT_TYPE_SOURCE(CAnimationUserEventRouterGOC, 0x917fd37d)

COMPONENT_INTERFACE_SOURCE(CAnimationUserEventRouterGOC, 0x917fd37d)

void CAnimationUserEventRouterGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

CAnimationUserEventRouterGOC::CAnimationUserEventRouterGOC(SGOComponentInfo& info)
: CGameObjectComponent(info), mRouter(*this) {}

CAnimationUserEventRouterGOC::~CAnimationUserEventRouterGOC() {}

void CAnimationUserEventRouterGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mUserEventSlot.reset();
}

void CAnimationUserEventRouterGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (IsReallyActive()) {
    SetRouterActive(mgr, true);
  }
}

void CAnimationUserEventRouterGOC::SetRouterActive(CStateManager& mgr, bool active) {
  if (active) {
    if (IRenderMethod* const method = EntityGOC()->FirstRenderMethod(mgr)) {
      if (CRenderMethodAnim* const animated = method->AsRenderAnimated()) {
        mUserEventSlot = animated->ConnectUserEvent(TFunctorR< void, CStateManager&, const CAnimUserNotify& >(
            this, &CAnimationUserEventRouterGOC::RouteAnimationUserEvent));
      }
    }
  } else {
    mUserEventSlot.reset();
  }
}

void CAnimationUserEventRouterGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  SetRouterActive(mgr, IsReallyActive());
}

void CAnimationUserEventRouterGOC::RouteAnimationUserEvent(CStateManager& mgr, const CAnimUserNotify& notify) {
  mRouter.RouteEvent(mgr, notify);
}

COMPONENT_CONSTRUCT(CAnimationUserEventRouterGOC)
COMPONENT_SIZE(CAnimationUserEventRouterGOC)
