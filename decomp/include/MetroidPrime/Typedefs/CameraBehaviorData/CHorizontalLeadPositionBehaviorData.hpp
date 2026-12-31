#pragma once

#include "MetroidPrime/ScriptLoader/SLdrHorizontalLeadPositionBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CHorizontalLeadPositionBehaviorData : public ICameraBehaviorData {
public:
  CHorizontalLeadPositionBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CHorizontalLeadPositionBehaviorData() override;

  TYPEDEF_CLASS(HorizontalLeadPositionBehaviorData);

  const SLdrHorizontalLeadPositionBehaviorData& GetData() const {
    return static_cast< const SLdrHorizontalLeadPositionBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CHorizontalLeadPositionBehaviorData, 0x18);
