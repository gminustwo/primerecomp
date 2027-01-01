#pragma once

#include "MetroidPrime/ScriptLoader/SLdrVerticalLeadPositionBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CVerticalLeadPositionBehaviorData : public ICameraBehaviorData {
public:
  CVerticalLeadPositionBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CVerticalLeadPositionBehaviorData() override;

  TYPEDEF_CLASS(VerticalLeadPositionBehaviorData);

  const SLdrVerticalLeadPositionBehaviorData& GetData() const {
    return static_cast< const SLdrVerticalLeadPositionBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CVerticalLeadPositionBehaviorData, 0x18);
