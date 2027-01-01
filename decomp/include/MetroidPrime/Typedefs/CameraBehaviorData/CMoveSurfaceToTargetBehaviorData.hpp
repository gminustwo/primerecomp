#pragma once

#include "MetroidPrime/ScriptLoader/SLdrMoveSurfaceToTargetBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CMoveSurfaceToTargetBehaviorData : public ICameraBehaviorData {
public:
  CMoveSurfaceToTargetBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CMoveSurfaceToTargetBehaviorData() override;

  TYPEDEF_CLASS(MoveSurfaceToTargetBehaviorData);

  const SLdrMoveSurfaceToTargetBehaviorData& GetData() const {
    return static_cast< const SLdrMoveSurfaceToTargetBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CMoveSurfaceToTargetBehaviorData, 0x18);
