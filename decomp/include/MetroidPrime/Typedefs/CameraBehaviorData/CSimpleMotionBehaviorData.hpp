#pragma once

#include "MetroidPrime/ScriptLoader/SLdrSimpleMotionBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CSimpleMotionBehaviorData : public ICameraBehaviorData {
public:
  CSimpleMotionBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CSimpleMotionBehaviorData() override;

  TYPEDEF_CLASS(SimpleMotionBehaviorData);

  const SLdrSimpleMotionBehaviorData& GetData() const {
    return static_cast< const SLdrSimpleMotionBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CSimpleMotionBehaviorData, 0x18);
