#pragma once

#include "MetroidPrime/ScriptLoader/SLdrTargetWhiskersBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CTargetWhiskersBehaviorData : public ICameraBehaviorData {
public:
  CTargetWhiskersBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CTargetWhiskersBehaviorData() override;

  TYPEDEF_CLASS(TargetWhiskersBehaviorData);

  const SLdrTargetWhiskersBehaviorData& GetData() const {
    return static_cast< const SLdrTargetWhiskersBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CTargetWhiskersBehaviorData, 0x18);
