#pragma once

#include "MetroidPrime/ScriptLoader/SLdrFrameTargetsPositionBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CFrameTargetsPositionBehaviorData : public ICameraBehaviorData {
public:
  CFrameTargetsPositionBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CFrameTargetsPositionBehaviorData() override;

  TYPEDEF_CLASS(FrameTargetsPositionBehaviorData);

  const SLdrFrameTargetsPositionBehaviorData& GetData() const {
    return static_cast< const SLdrFrameTargetsPositionBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CFrameTargetsPositionBehaviorData, 0x18);
