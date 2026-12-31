#pragma once

#include "MetroidPrime/ScriptLoader/SLdrOffsetPositionBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class COffsetPositionBehaviorData : public ICameraBehaviorData {
public:
  COffsetPositionBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~COffsetPositionBehaviorData() override;

  TYPEDEF_CLASS(OffsetPositionBehaviorData);

  const SLdrOffsetPositionBehaviorData& GetData() const {
    return static_cast< const SLdrOffsetPositionBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(COffsetPositionBehaviorData, 0x18);
