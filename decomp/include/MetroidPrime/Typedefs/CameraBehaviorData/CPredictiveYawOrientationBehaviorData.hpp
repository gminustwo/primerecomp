#pragma once

#include "MetroidPrime/ScriptLoader/SLdrPredictiveYawOrientationBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CPredictiveYawOrientationBehaviorData : public ICameraBehaviorData {
public:
  CPredictiveYawOrientationBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CPredictiveYawOrientationBehaviorData() override;

  TYPEDEF_CLASS(PredictiveYawOrientationBehaviorData);

  const SLdrPredictiveYawOrientationBehaviorData& GetData() const {
    return static_cast< const SLdrPredictiveYawOrientationBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CPredictiveYawOrientationBehaviorData, 0x18);
