#pragma once

#include "MetroidPrime/ScriptLoader/SLdrSurfacePositionBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CSurfacePositionBehaviorData : public ICameraBehaviorData {
public:
  CSurfacePositionBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CSurfacePositionBehaviorData() override;

  TYPEDEF_CLASS(SurfacePositionBehaviorData);

  const SLdrSurfacePositionBehaviorData& GetData() const {
    return static_cast< const SLdrSurfacePositionBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CSurfacePositionBehaviorData, 0x18);
