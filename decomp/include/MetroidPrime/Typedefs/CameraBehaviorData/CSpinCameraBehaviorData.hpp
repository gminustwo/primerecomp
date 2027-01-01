#pragma once

#include "MetroidPrime/ScriptLoader/SLdrSpinCameraBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CSpinCameraBehaviorData : public ICameraBehaviorData {
public:
  CSpinCameraBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CSpinCameraBehaviorData() override;

  TYPEDEF_CLASS(SpinCameraBehaviorData);

  const SLdrSpinCameraBehaviorData& GetData() const {
    return static_cast< const SLdrSpinCameraBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CSpinCameraBehaviorData, 0x18);
