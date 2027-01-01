#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCombatPredictiveOrientationBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CCombatPredictiveOrientationBehaviorData : public ICameraBehaviorData {
public:
  CCombatPredictiveOrientationBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCombatPredictiveOrientationBehaviorData() override;

  TYPEDEF_CLASS(CombatPredictiveOrientationBehaviorData);

  const SLdrCombatPredictiveOrientationBehaviorData& GetData() const { return *mData; }

private:
  // The same as mProperties. Only this one keeps it.
  const SLdrCombatPredictiveOrientationBehaviorData* mData;
};
CHECK_SIZEOF(CCombatPredictiveOrientationBehaviorData, 0x20);
