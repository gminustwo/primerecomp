#pragma once

#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

// One part of what a camera does, such as following its target. NCameraBuilder makes a CCameraBehavior of it.
class ICameraBehaviorData : public ITypedefInterface {
public:
  ICameraBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~ICameraBehaviorData() override;

  TYPEDEF_INTERFACE(CameraBehaviorData);
};
CHECK_SIZEOF(ICameraBehaviorData, 0x18);
