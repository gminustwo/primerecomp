#pragma once

#include "MetroidPrime/ScriptLoader/SLdrChaseBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CChaseBehaviorData : public ICameraBehaviorData {
public:
  CChaseBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CChaseBehaviorData() override;

  TYPEDEF_CLASS(ChaseBehaviorData);

  const SLdrChaseBehaviorData& GetData() const { return static_cast< const SLdrChaseBehaviorData& >(*mProperties); }
};
CHECK_SIZEOF(CChaseBehaviorData, 0x18);
