#pragma once

#include "MetroidPrime/ScriptLoader/SLdrFOVInputBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CFOVInputBehaviorData : public ICameraBehaviorData {
public:
  CFOVInputBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CFOVInputBehaviorData() override;

  TYPEDEF_CLASS(FOVInputBehaviorData);

  const SLdrFOVInputBehaviorData& GetData() const {
    return static_cast< const SLdrFOVInputBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CFOVInputBehaviorData, 0x18);
