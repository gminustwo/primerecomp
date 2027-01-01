#pragma once

#include "MetroidPrime/ScriptLoader/SLdrFreelookYawBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CFreelookYawBehaviorData : public ICameraBehaviorData {
public:
  CFreelookYawBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CFreelookYawBehaviorData() override;

  TYPEDEF_CLASS(FreelookYawBehaviorData);

  const SLdrFreelookYawBehaviorData& GetData() const {
    return static_cast< const SLdrFreelookYawBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CFreelookYawBehaviorData, 0x18);
