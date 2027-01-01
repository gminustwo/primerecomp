#pragma once

#include "MetroidPrime/ScriptLoader/SLdrMP1CameraBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CMP1CameraBehaviorData : public ICameraBehaviorData {
public:
  CMP1CameraBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CMP1CameraBehaviorData() override;

  TYPEDEF_CLASS(MP1CameraBehaviorData);

  const SLdrMP1CameraBehaviorData& GetData() const {
    return static_cast< const SLdrMP1CameraBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CMP1CameraBehaviorData, 0x18);
