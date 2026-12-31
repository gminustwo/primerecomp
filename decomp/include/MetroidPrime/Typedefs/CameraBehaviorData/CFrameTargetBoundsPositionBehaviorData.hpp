#pragma once

#include "MetroidPrime/ScriptLoader/SLdrFrameTargetBoundsPositionBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CFrameTargetBoundsPositionBehaviorData : public ICameraBehaviorData {
public:
  CFrameTargetBoundsPositionBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CFrameTargetBoundsPositionBehaviorData() override;

  TYPEDEF_CLASS(FrameTargetBoundsPositionBehaviorData);

  const SLdrFrameTargetBoundsPositionBehaviorData& GetData() const {
    return static_cast< const SLdrFrameTargetBoundsPositionBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CFrameTargetBoundsPositionBehaviorData, 0x18);
