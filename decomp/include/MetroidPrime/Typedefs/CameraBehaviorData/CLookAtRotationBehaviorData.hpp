#pragma once

#include "MetroidPrime/ScriptLoader/SLdrLookAtRotationBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CLookAtRotationBehaviorData : public ICameraBehaviorData {
public:
  CLookAtRotationBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CLookAtRotationBehaviorData() override;

  TYPEDEF_CLASS(LookAtRotationBehaviorData);

  const SLdrLookAtRotationBehaviorData& GetData() const {
    return static_cast< const SLdrLookAtRotationBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CLookAtRotationBehaviorData, 0x18);
