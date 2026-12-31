#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CBakedLightingPriorityModifierMP1GOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CBakedLightingPriorityModifierMP1GOC);

  CBakedLightingPriorityModifierMP1GOC(SGOComponentInfo& info);
  ~CBakedLightingPriorityModifierMP1GOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
};
CHECK_SIZEOF(CBakedLightingPriorityModifierMP1GOC, 0x40);
