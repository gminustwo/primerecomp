#pragma once

#include "MetroidPrime/ScriptLoader/SLdrLockOnCameraBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CLockOnCameraBehaviorData : public ICameraBehaviorData {
public:
  CLockOnCameraBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CLockOnCameraBehaviorData() override;

  TYPEDEF_CLASS(LockOnCameraBehaviorData);

  const SLdrLockOnCameraBehaviorData& GetData() const {
    return static_cast< const SLdrLockOnCameraBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CLockOnCameraBehaviorData, 0x18);
