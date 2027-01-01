#pragma once

#include "MetroidPrime/ScriptLoader/SLdrITriggerDetectionStates.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

class CEntityGOC;
class CStateManager;

// Whether an object does what a trigger looks for.
class ITriggerDetectionStates : public ITypedefInterface {
public:
  ITriggerDetectionStates(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~ITriggerDetectionStates() override;

  TYPEDEF_INTERFACE(TriggerDetectionStates);

  virtual bool EntityHasAnyDetectionState(const CStateManager& mgr, const CEntityGOC& entity) const = 0;
};
CHECK_SIZEOF(ITriggerDetectionStates, 0x18);
