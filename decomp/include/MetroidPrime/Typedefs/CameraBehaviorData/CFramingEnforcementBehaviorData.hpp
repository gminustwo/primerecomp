#pragma once

#include "MetroidPrime/ScriptLoader/SLdrFramingEnforcementBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CFramingEnforcementBehaviorData : public ICameraBehaviorData {
public:
  CFramingEnforcementBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CFramingEnforcementBehaviorData() override;

  TYPEDEF_CLASS(FramingEnforcementBehaviorData);

  const SLdrFramingEnforcementBehaviorData& GetData() const {
    return static_cast< const SLdrFramingEnforcementBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CFramingEnforcementBehaviorData, 0x18);
