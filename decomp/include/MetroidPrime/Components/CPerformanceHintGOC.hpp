#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/SPerformanceHint.hpp"
#include "types.h"

// // Says how far the picture's resolution may go down here.
class CPerformanceHintGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CPerformanceHintGOC);

  CPerformanceHintGOC(SGOComponentInfo& info);
  ~CPerformanceHintGOC() override; // inline in the game
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void InitializeHint();

  void AddToPerformanceHintManager(CStateManager& mgr);

private:
  SPerformanceHint mHint;
};
CHECK_SIZEOF(CPerformanceHintGOC, 0x80);
