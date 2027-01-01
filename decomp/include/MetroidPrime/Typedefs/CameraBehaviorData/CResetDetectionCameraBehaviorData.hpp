#pragma once

#include "MetroidPrime/ScriptLoader/SLdrResetDetectionCameraBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CResetDetectionCameraBehaviorData : public ICameraBehaviorData {
public:
  CResetDetectionCameraBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CResetDetectionCameraBehaviorData() override;

  TYPEDEF_CLASS(ResetDetectionCameraBehaviorData);

  const SLdrResetDetectionCameraBehaviorData& GetData() const {
    return static_cast< const SLdrResetDetectionCameraBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CResetDetectionCameraBehaviorData, 0x18);
