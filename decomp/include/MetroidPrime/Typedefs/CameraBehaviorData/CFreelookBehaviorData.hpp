#pragma once

#include "MetroidPrime/ScriptLoader/SLdrFreelookBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CFreelookBehaviorData : public ICameraBehaviorData {
public:
  CFreelookBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CFreelookBehaviorData() override;

  TYPEDEF_CLASS(FreelookBehaviorData);

  const SLdrFreelookBehaviorData& GetData() const {
    return static_cast< const SLdrFreelookBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CFreelookBehaviorData, 0x18);
