#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

// Something that runs for a while.
class ITimerGOC : public CGameObjectComponent {
public:
  inline ITimerGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}
  inline ~ITimerGOC() override {}
  EComponentInterfaceType GetInterfaceType() const override;
  virtual float GetTime() const = 0;
  virtual float GetTimePercentage() const = 0;
  virtual float GetTimeRange() const = 0;
  virtual void SetTime(float time, CStateManager& mgr) = 0;
};
