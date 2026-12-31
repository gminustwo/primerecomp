#include "MetroidPrime/Typedefs/DynamicControl/CDynamicControlDebugMenuRealMultiplier.hpp"

#include "MetroidPrime/CGameGlobalObjects.hpp"
#include "MetroidPrime/NDynamicControlHelper.hpp"
#include "MetroidPrime/NScriptingDefaults.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDebugMenuDataReal.hpp"

static rstl::rc_ptr< IDynamicControl > Build(const rstl::rc_ptr< STypedefInterfaceProperties >& properties) {
  const rstl::auto_ptr< IDynamicControl > control =
      IDynamicControl::BuildFromScriptData(reinterpret_cast< const rstl::rc_ptr< SLdrIDynamicControl >& >(properties));
  return control.owns() ? rstl::rc_ptr< IDynamicControl >(control.release()) : rstl::rc_ptr< IDynamicControl >();
}

CDynamicControlDebugMenuRealMultiplier::CDynamicControlDebugMenuRealMultiplier(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IDynamicControl(properties), mControl(Build(GetData().mControl)) {
  if (GetData().mAddToDebugMenu && GetData().mMenuData) {
    CGameGlobalObjects::ScriptingDefaultsDataManager().InsertRealDefault(GetData().mName,
                                                                         GetData().mMenuData->mDefault);
  }
}

CDynamicControlDebugMenuRealMultiplier::~CDynamicControlDebugMenuRealMultiplier() {}

TYPEDEF_CLASS_SOURCE(DynamicControlDebugMenuRealMultiplier, 0xc918d2d1)
TYPEDEF_CLASS_BUILDS(DynamicControlDebugMenuRealMultiplier, DynamicControl)

float CDynamicControlDebugMenuRealMultiplier::GetAnalogInput(const CFinalInput& input) const {
  const float factor = GetValue();
  return factor * NDynamicControlHelper::GetAnalogInput(mControl, input);
}

float CDynamicControlDebugMenuRealMultiplier::GetPreviousAnalogInput(const CFinalInput& input) const {
  const float factor = GetValue();
  return factor * NDynamicControlHelper::GetPreviousAnalogInput(mControl, input);
}

bool CDynamicControlDebugMenuRealMultiplier::GetDigitalHeldInput(const CFinalInput& input) const {
  return NDynamicControlHelper::GetDigitalHeldInput(mControl, input);
}

bool CDynamicControlDebugMenuRealMultiplier::GetDigitalPressedInput(const CFinalInput& input) const {
  return NDynamicControlHelper::GetDigitalPressedInput(mControl, input);
}

bool CDynamicControlDebugMenuRealMultiplier::GetDigitalReleasedInput(const CFinalInput& input) const {
  return NDynamicControlHelper::GetDigitalReleasedInput(mControl, input);
}

IDynamicControl::EDigitalInput CDynamicControlDebugMenuRealMultiplier::GetDigitalInput(const CFinalInput& input) const {
  return NDynamicControlHelper::GetDigitalInput(mControl, input);
}

float CDynamicControlDebugMenuRealMultiplier::GetValue() const {
  return CGameGlobalObjects::GetScriptingDefaultsDataManager().GetRealDefault(GetData().mName);
}

CDynamicControlDebugMenuRealMultiplier::CDynamicControlDebugMenuRealMultiplier(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties, const rstl::rc_ptr< IDynamicControl >& control)
: IDynamicControl(properties), mControl(control) {}
