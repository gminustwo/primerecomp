#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

// Hides the head-up display while it is active.
class CHUDSuppressorGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CHUDSuppressorGOC);

  CHUDSuppressorGOC(SGOComponentInfo& info);
  ~CHUDSuppressorGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
};
CHECK_SIZEOF(CHUDSuppressorGOC, 0x40);
