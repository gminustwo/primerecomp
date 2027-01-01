#pragma once

#include "MetroidPrime/ScriptLoader/SLdrPrimaryTargetTrackingBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CPrimaryTargetTrackingBehaviorData : public ICameraBehaviorData {
public:
  CPrimaryTargetTrackingBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CPrimaryTargetTrackingBehaviorData() override;

  TYPEDEF_CLASS(PrimaryTargetTrackingBehaviorData);

  const SLdrPrimaryTargetTrackingBehaviorData& GetData() const {
    return static_cast< const SLdrPrimaryTargetTrackingBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CPrimaryTargetTrackingBehaviorData, 0x18);
