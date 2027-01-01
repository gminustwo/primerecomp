#pragma once

#include "MetroidPrime/ScriptLoader/SLdrRestrictPositionCameraBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CRestrictPositionCameraBehaviorData : public ICameraBehaviorData {
public:
  CRestrictPositionCameraBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CRestrictPositionCameraBehaviorData() override;

  TYPEDEF_CLASS(RestrictPositionCameraBehaviorData);

  const SLdrRestrictPositionCameraBehaviorData& GetData() const {
    return static_cast< const SLdrRestrictPositionCameraBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CRestrictPositionCameraBehaviorData, 0x18);
