#pragma once

#include "MetroidPrime/ScriptLoader/SLdrAnimatedCameraBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CAnimatedCameraBehaviorData : public ICameraBehaviorData {
public:
  CAnimatedCameraBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CAnimatedCameraBehaviorData() override;

  TYPEDEF_CLASS(AnimatedCameraBehaviorData);

  const SLdrAnimatedCameraBehaviorData& GetData() const {
    return static_cast< const SLdrAnimatedCameraBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CAnimatedCameraBehaviorData, 0x18);
