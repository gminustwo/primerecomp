#pragma once

#include "MetroidPrime/ScriptLoader/SLdrTransformCameraHintBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CTransformCameraHintBehaviorData : public ICameraBehaviorData {
public:
  CTransformCameraHintBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CTransformCameraHintBehaviorData() override;

  TYPEDEF_CLASS(TransformCameraHintBehaviorData);

  const SLdrTransformCameraHintBehaviorData& GetData() const {
    return static_cast< const SLdrTransformCameraHintBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CTransformCameraHintBehaviorData, 0x18);
