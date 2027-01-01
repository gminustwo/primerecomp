#pragma once

#include "MetroidPrime/ScriptLoader/SLdrAimTargetingMultiTargetCentroid.hpp"
#include "MetroidPrime/Typedefs/AimTargeting/IAimTargeting.hpp"

class CAimTargetingMultiTargetCentroid : public IAimTargeting {
public:
  CAimTargetingMultiTargetCentroid(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CAimTargetingMultiTargetCentroid() override;

  TYPEDEF_CLASS(AimTargetingMultiTargetCentroid);

  const SLdrCommonAimTargetingData& GetCommonData() const override;
  IAimTargeting::SAimTargetData CalculateAimTargetData(const CStateManager& mgr, const CEntityGOC& shooter,
                                                       const CEntityGOC& target, int index, float time) override;

private:
  const SLdrAimTargetingMultiTargetCentroid& GetData() const {
    return static_cast< const SLdrAimTargetingMultiTargetCentroid& >(*mProperties);
  }
};
CHECK_SIZEOF(CAimTargetingMultiTargetCentroid, 0x18);
