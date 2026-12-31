#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CAreaOcclusionModifierMP1GOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CAreaOcclusionModifierMP1GOC);

  CAreaOcclusionModifierMP1GOC(SGOComponentInfo& info);
  ~CAreaOcclusionModifierMP1GOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetAreaVisible(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetAreaOccluded(CStateManager& mgr, const CScriptMsg& msg);
};
CHECK_SIZEOF(CAreaOcclusionModifierMP1GOC, 0x40);
