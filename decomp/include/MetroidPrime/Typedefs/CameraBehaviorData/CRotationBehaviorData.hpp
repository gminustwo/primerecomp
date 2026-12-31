#pragma once

#include "MetroidPrime/ScriptLoader/SLdrRotationBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CRotationBehaviorData : public ICameraBehaviorData {
public:
  CRotationBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CRotationBehaviorData() override;

  TYPEDEF_CLASS(RotationBehaviorData);

  const SLdrRotationBehaviorData& GetData() const {
    return static_cast< const SLdrRotationBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CRotationBehaviorData, 0x18);
