#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CCameraLetterBoxGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CCameraLetterBoxGOC);

  CCameraLetterBoxGOC(SGOComponentInfo& info);
  ~CCameraLetterBoxGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Increment(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Decrement(CStateManager& mgr, const CScriptMsg& msg);

  static NScriptMsg::EScriptEvent GetFullyEnabledEvent();
  static NScriptMsg::EScriptEvent GetFullyDisabledEvent();

private:
  void EnableLetterbox(CStateManager& mgr);
  void DisableLetterbox(CStateManager& mgr);

  bool mEnabled; // the name is a guess
};
CHECK_SIZEOF(CCameraLetterBoxGOC, 0x80);
