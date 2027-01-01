#pragma once

#include "MetroidPrime/ScriptLoader/SLdrSidescrollPositionBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CSidescrollPositionBehaviorData : public ICameraBehaviorData {
public:
  CSidescrollPositionBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CSidescrollPositionBehaviorData() override;

  TYPEDEF_CLASS(SidescrollPositionBehaviorData);

  const SLdrSidescrollPositionBehaviorData& GetData() const {
    return static_cast< const SLdrSidescrollPositionBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CSidescrollPositionBehaviorData, 0x18);
