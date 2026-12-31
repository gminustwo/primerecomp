#pragma once

#include "MetroidPrime/ScriptLoader/SLdrSurfaceInputBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CSurfaceInputBehaviorData : public ICameraBehaviorData {
public:
  CSurfaceInputBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CSurfaceInputBehaviorData() override;

  TYPEDEF_CLASS(SurfaceInputBehaviorData);

  const SLdrSurfaceInputBehaviorData& GetData() const {
    return static_cast< const SLdrSurfaceInputBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CSurfaceInputBehaviorData, 0x18);
