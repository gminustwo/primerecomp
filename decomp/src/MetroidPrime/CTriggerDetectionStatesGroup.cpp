#include "MetroidPrime/CTriggerDetectionStatesGroup.hpp"

#include "MetroidPrime/ScriptLoader/SLdrTriggerDetectionStatesGroup.hpp"

static rstl::auto_ptr< ITriggerDetectionStates > Build(const rstl::rc_ptr< STypedefInterfaceProperties >& properties) {
  return ITriggerDetectionStates::BuildFromScriptData(
      reinterpret_cast< const rstl::rc_ptr< SLdrITriggerDetectionStates >& >(properties));
}

CTriggerDetectionStatesGroup::CTriggerDetectionStatesGroup(const SLdrTriggerDetectionStatesGroup& data)
: mUseWanted(data.mUseWantedStates)
, mUseUnwanted(data.mUseUnwantedStates)
, mWanted(mUseWanted ? Build(data.mWantedStates) : rstl::auto_ptr< ITriggerDetectionStates >())
, mUnwanted(mUseUnwanted ? Build(data.mUnwantedStates) : rstl::auto_ptr< ITriggerDetectionStates >()) {}

bool CTriggerDetectionStatesGroup::EntityPassesDetectionLogic(const CStateManager& mgr,
                                                              const CEntityGOC& entity) const {
  if (mUseWanted && mWanted.get() != nullptr && !mWanted->EntityHasAnyDetectionState(mgr, entity)) {
    return false;
  }
  if (mUseUnwanted && mUnwanted.get() != nullptr && mUnwanted->EntityHasAnyDetectionState(mgr, entity)) {
    return false;
  }
  return true;
}
