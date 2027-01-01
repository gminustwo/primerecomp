#pragma once

#include "MetroidPrime/ScriptLoader/SLdrPredictivePitchOrientationBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CPredictivePitchOrientationBehaviorData : public ICameraBehaviorData {
public:
  CPredictivePitchOrientationBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CPredictivePitchOrientationBehaviorData() override;

  TYPEDEF_CLASS(PredictivePitchOrientationBehaviorData);

  const SLdrPredictivePitchOrientationBehaviorData& GetData() const {
    return static_cast< const SLdrPredictivePitchOrientationBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CPredictivePitchOrientationBehaviorData, 0x18);
