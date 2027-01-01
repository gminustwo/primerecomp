#pragma once

#include "MetroidPrime/ScriptLoader/SLdrAdoptCameraStateBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CAdoptCameraStateBehaviorData : public ICameraBehaviorData {
public:
  CAdoptCameraStateBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CAdoptCameraStateBehaviorData() override;

  TYPEDEF_CLASS(AdoptCameraStateBehaviorData);

  const SLdrAdoptCameraStateBehaviorData& GetData() const {
    return static_cast< const SLdrAdoptCameraStateBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CAdoptCameraStateBehaviorData, 0x18);
