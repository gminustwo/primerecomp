#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IAimTargetGOC.hpp"
#include "types.h"

// A place to aim at that is part of an object one can lock on to.
class CGenericAimTargetGOC : public IAimTargetGOC {
public:
  COMPONENT_CASTS(CGenericAimTargetGOC);

  CGenericAimTargetGOC(SGOComponentInfo& info);
  ~CGenericAimTargetGOC() override;
  EGOComponentType GetComponentType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  IAimTargeting::SAimTargetData CalculateAimTargetData(const CStateManager& mgr, int index, float time) const override;
  NScriptMsg::EScriptLink GetOrbitTargetScriptLink() const override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void NotifyParentOrbitTargetIsActive(CStateManager& mgr);
  void NotifyParentOrbitTargetIsNoLongerActive(CStateManager& mgr);
};
CHECK_SIZEOF(CGenericAimTargetGOC, 0x40);
