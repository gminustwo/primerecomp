#pragma once

#include "MetroidPrime/ScriptLoader/SLdrPanTiltBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CPanTiltBehaviorData : public ICameraBehaviorData {
public:
  CPanTiltBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CPanTiltBehaviorData() override;

  TYPEDEF_CLASS(PanTiltBehaviorData);

  const SLdrPanTiltBehaviorData& GetData() const { return static_cast< const SLdrPanTiltBehaviorData& >(*mProperties); }
};
CHECK_SIZEOF(CPanTiltBehaviorData, 0x18);
