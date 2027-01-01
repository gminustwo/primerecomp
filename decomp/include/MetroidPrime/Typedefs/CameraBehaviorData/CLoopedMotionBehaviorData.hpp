#pragma once

#include "MetroidPrime/ScriptLoader/SLdrLoopedMotionBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CLoopedMotionBehaviorData : public ICameraBehaviorData {
public:
  CLoopedMotionBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CLoopedMotionBehaviorData() override;

  TYPEDEF_CLASS(LoopedMotionBehaviorData);

  const SLdrLoopedMotionBehaviorData& GetData() const {
    return static_cast< const SLdrLoopedMotionBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CLoopedMotionBehaviorData, 0x18);
