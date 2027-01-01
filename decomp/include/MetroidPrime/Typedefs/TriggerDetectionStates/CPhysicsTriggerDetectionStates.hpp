#pragma once

#include "MetroidPrime/ScriptLoader/SLdrPhysicsTriggerDetectionStates.hpp"
#include "MetroidPrime/Typedefs/TriggerDetectionStates/ITriggerDetectionStates.hpp"

class CPhysicsTriggerDetectionStates : public ITriggerDetectionStates {
public:
  CPhysicsTriggerDetectionStates(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CPhysicsTriggerDetectionStates() override;

  TYPEDEF_CLASS(PhysicsTriggerDetectionStates);

  bool EntityHasAnyDetectionState(const CStateManager& mgr, const CEntityGOC& entity) const override;

private:
  const SLdrPhysicsTriggerDetectionStates& GetData() const {
    return static_cast< const SLdrPhysicsTriggerDetectionStates& >(*mProperties);
  }
};
CHECK_SIZEOF(CPhysicsTriggerDetectionStates, 0x18);
