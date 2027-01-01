#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CCinematicSkipHandlerGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CCinematicSkipHandlerGOC);

  CCinematicSkipHandlerGOC(SGOComponentInfo& info);
  ~CCinematicSkipHandlerGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Enable(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Disable(CStateManager& mgr, const CScriptMsg& msg);
  void Enable(CStateManager& mgr);
  void Disable(CStateManager& mgr);

private:
  bool mEnabled;
};
CHECK_SIZEOF(CCinematicSkipHandlerGOC, 0x80);
