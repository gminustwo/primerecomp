#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

// Turns groups of objects on, which are off otherwise to save time.
class CPerformanceGroupControllerGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CPerformanceGroupControllerGOC);

  CPerformanceGroupControllerGOC(SGOComponentInfo& info);
  ~CPerformanceGroupControllerGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_TurnOff(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_TurnOn(CStateManager& mgr, const CScriptMsg& msg);

private:
  bool mOn;
};
CHECK_SIZEOF(CPerformanceGroupControllerGOC, 0x80);
