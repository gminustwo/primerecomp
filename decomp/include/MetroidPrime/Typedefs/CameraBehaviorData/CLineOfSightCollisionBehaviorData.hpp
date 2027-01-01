#pragma once

#include "MetroidPrime/ScriptLoader/SLdrLineOfSightCollisionBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CLineOfSightCollisionBehaviorData : public ICameraBehaviorData {
public:
  CLineOfSightCollisionBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CLineOfSightCollisionBehaviorData() override;

  TYPEDEF_CLASS(LineOfSightCollisionBehaviorData);

  const SLdrLineOfSightCollisionBehaviorData& GetData() const {
    return static_cast< const SLdrLineOfSightCollisionBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CLineOfSightCollisionBehaviorData, 0x18);
