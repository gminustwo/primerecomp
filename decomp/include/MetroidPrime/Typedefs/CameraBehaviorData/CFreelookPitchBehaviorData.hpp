#pragma once

#include "MetroidPrime/ScriptLoader/SLdrFreelookPitchBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CFreelookPitchBehaviorData : public ICameraBehaviorData {
public:
  CFreelookPitchBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CFreelookPitchBehaviorData() override;

  TYPEDEF_CLASS(FreelookPitchBehaviorData);

  const SLdrFreelookPitchBehaviorData& GetData() const {
    return static_cast< const SLdrFreelookPitchBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CFreelookPitchBehaviorData, 0x18);
