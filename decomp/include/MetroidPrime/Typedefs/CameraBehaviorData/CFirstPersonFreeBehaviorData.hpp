#pragma once

#include "MetroidPrime/ScriptLoader/SLdrFirstPersonFreeBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CFirstPersonFreeBehaviorData : public ICameraBehaviorData {
public:
  CFirstPersonFreeBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CFirstPersonFreeBehaviorData() override;

  TYPEDEF_CLASS(FirstPersonFreeBehaviorData);

  const SLdrFirstPersonFreeBehaviorData& GetData() const {
    return static_cast< const SLdrFirstPersonFreeBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CFirstPersonFreeBehaviorData, 0x18);
