#pragma once

#include "MetroidPrime/ScriptLoader/SLdrSidescrollerTrackingBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CSidescrollerTrackingBehaviorData : public ICameraBehaviorData {
public:
  CSidescrollerTrackingBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CSidescrollerTrackingBehaviorData() override;

  TYPEDEF_CLASS(SidescrollerTrackingBehaviorData);

  const SLdrSidescrollerTrackingBehaviorData& GetData() const {
    return static_cast< const SLdrSidescrollerTrackingBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CSidescrollerTrackingBehaviorData, 0x18);
