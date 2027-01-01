#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

// // Has the music change to another mix.
class CMusicStateControllerGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CMusicStateControllerGOC);

  CMusicStateControllerGOC(SGOComponentInfo& info);
  ~CMusicStateControllerGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_TransitionToAndPause(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_TransitionToAndPlay(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void NotifyTransitionStarted(CStateManager& mgr);

  void NotifyTransitionFinished(CStateManager& mgr);
};
CHECK_SIZEOF(CMusicStateControllerGOC, 0x40);
