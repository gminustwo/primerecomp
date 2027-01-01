#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/EScriptLink.hpp"
#include "MetroidPrime/Typedefs/AimTargeting/IAimTargeting.hpp"
#include "types.h"

// A place that weapons and enemies aim at.
class IAimTargetGOC : public CGameObjectComponent {
public:
  inline IAimTargetGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}
  inline ~IAimTargetGOC() override {}
  EComponentInterfaceType GetInterfaceType() const override;

  virtual IAimTargeting::SAimTargetData CalculateAimTargetData(const CStateManager& mgr, int index,
                                                               float time) const = 0;
  virtual NScriptMsg::EScriptLink GetOrbitTargetScriptLink() const = 0;
};
