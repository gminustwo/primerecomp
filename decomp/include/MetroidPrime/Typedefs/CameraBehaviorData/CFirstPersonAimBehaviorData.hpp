#pragma once

#include "MetroidPrime/ScriptLoader/SLdrFirstPersonAimBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CFirstPersonAimBehaviorData : public ICameraBehaviorData {
public:
  CFirstPersonAimBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CFirstPersonAimBehaviorData() override;

  TYPEDEF_CLASS(FirstPersonAimBehaviorData);

  const SLdrFirstPersonAimBehaviorData& GetData() const {
    return static_cast< const SLdrFirstPersonAimBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CFirstPersonAimBehaviorData, 0x18);
