#pragma once

#include "MetroidPrime/ScriptLoader/SLdrFollowLocatorCameraBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CFollowLocatorCameraBehaviorData : public ICameraBehaviorData {
public:
  CFollowLocatorCameraBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CFollowLocatorCameraBehaviorData() override;

  TYPEDEF_CLASS(FollowLocatorCameraBehaviorData);

  const SLdrFollowLocatorCameraBehaviorData& GetData() const {
    return static_cast< const SLdrFollowLocatorCameraBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CFollowLocatorCameraBehaviorData, 0x18);
