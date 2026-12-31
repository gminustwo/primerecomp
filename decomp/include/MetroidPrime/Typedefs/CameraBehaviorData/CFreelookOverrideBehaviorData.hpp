#pragma once

#include "MetroidPrime/ScriptLoader/SLdrFreelookOverrideBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CFreelookOverrideBehaviorData : public ICameraBehaviorData {
public:
  CFreelookOverrideBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CFreelookOverrideBehaviorData() override;

  TYPEDEF_CLASS(FreelookOverrideBehaviorData);

  const SLdrFreelookOverrideBehaviorData& GetData() const {
    return static_cast< const SLdrFreelookOverrideBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CFreelookOverrideBehaviorData, 0x18);
