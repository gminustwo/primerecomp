#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

// Puts other state machines in the place of sub flows once everything in the area is there.
class CFSMHotSwapperGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CFSMHotSwapperGOC);

  CFSMHotSwapperGOC(SGOComponentInfo& info);
  ~CFSMHotSwapperGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
};
CHECK_SIZEOF(CFSMHotSwapperGOC, 0x40);
