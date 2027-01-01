#pragma once

#include "MetroidPrime/ScriptLoader/SLdrOrbitLookAtBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class COrbitLookAtBehaviorData : public ICameraBehaviorData {
public:
  COrbitLookAtBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~COrbitLookAtBehaviorData() override;

  TYPEDEF_CLASS(OrbitLookAtBehaviorData);

  const SLdrOrbitLookAtBehaviorData& GetData() const {
    return static_cast< const SLdrOrbitLookAtBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(COrbitLookAtBehaviorData, 0x18);
