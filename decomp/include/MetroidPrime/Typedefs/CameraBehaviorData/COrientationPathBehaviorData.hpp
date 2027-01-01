#pragma once

#include "MetroidPrime/ScriptLoader/SLdrOrientationPathBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class COrientationPathBehaviorData : public ICameraBehaviorData {
public:
  COrientationPathBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~COrientationPathBehaviorData() override;

  TYPEDEF_CLASS(OrientationPathBehaviorData);

  const SLdrOrientationPathBehaviorData& GetData() const {
    return static_cast< const SLdrOrientationPathBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(COrientationPathBehaviorData, 0x18);
