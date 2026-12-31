#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCameraTargetOrientationBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CCameraTargetOrientationBehaviorData : public ICameraBehaviorData {
public:
  CCameraTargetOrientationBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCameraTargetOrientationBehaviorData() override;

  TYPEDEF_CLASS(CameraTargetOrientationBehaviorData);

  const SLdrCameraTargetOrientationBehaviorData& GetData() const {
    return static_cast< const SLdrCameraTargetOrientationBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CCameraTargetOrientationBehaviorData, 0x18);
