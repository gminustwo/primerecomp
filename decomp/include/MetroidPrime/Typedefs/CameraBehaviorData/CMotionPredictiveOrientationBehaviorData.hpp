#pragma once

#include "MetroidPrime/ScriptLoader/SLdrMotionPredictiveOrientationBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CMotionPredictiveOrientationBehaviorData : public ICameraBehaviorData {
public:
  CMotionPredictiveOrientationBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CMotionPredictiveOrientationBehaviorData() override;

  TYPEDEF_CLASS(MotionPredictiveOrientationBehaviorData);

  const SLdrMotionPredictiveOrientationBehaviorData& GetData() const {
    return static_cast< const SLdrMotionPredictiveOrientationBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CMotionPredictiveOrientationBehaviorData, 0x18);
