#pragma once

#include "MetroidPrime/CAnimationUserEventRouter.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CAnimUserNotify;

class CAnimationUserEventRouterGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CAnimationUserEventRouterGOC);

  CAnimationUserEventRouterGOC(SGOComponentInfo& info);
  ~CAnimationUserEventRouterGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void SetRouterActive(CStateManager& mgr, bool active);
  void RouteAnimationUserEvent(CStateManager& mgr, const CAnimUserNotify& notify);
  inline CAnimationUserEventRouter& Router() { return mRouter; } // the name is a guess

private:
  CAnimationUserEventRouter mRouter;
  rstl::single_ptr< ISlot > mUserEventSlot;
};
CHECK_SIZEOF(CAnimationUserEventRouterGOC, 0x80);
