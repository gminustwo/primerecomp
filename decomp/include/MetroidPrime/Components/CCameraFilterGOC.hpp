#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CCameraFilterGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CCameraFilterGOC);

  CCameraFilterGOC(SGOComponentInfo& info);
  ~CCameraFilterGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Increment(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Decrement(CStateManager& mgr, const CScriptMsg& msg);

  static NScriptMsg::EScriptEvent GetFullyEnabledEvent();
  static NScriptMsg::EScriptEvent GetFullyDisabledEvent();

private:
  void EnableFilter(CStateManager& mgr);
  void DisableFilter(CStateManager& mgr);

  bool mEnabled; // the name is a guess
};
CHECK_SIZEOF(CCameraFilterGOC, 0x80);
