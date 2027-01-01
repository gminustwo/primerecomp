#include "MetroidPrime/Typedefs/DynamicControl/CDynamicControlDebugMenuBoolean.hpp"

#include "MetroidPrime/CGameGlobalObjects.hpp"
#include "MetroidPrime/NDynamicControlHelper.hpp"
#include "MetroidPrime/NScriptingDefaults.hpp"

static rstl::rc_ptr< IDynamicControl > Build(const rstl::rc_ptr< STypedefInterfaceProperties >& properties) {
  const rstl::auto_ptr< IDynamicControl > control =
      IDynamicControl::BuildFromScriptData(reinterpret_cast< const rstl::rc_ptr< SLdrIDynamicControl >& >(properties));
  return control.owns() ? rstl::rc_ptr< IDynamicControl >(control.release()) : rstl::rc_ptr< IDynamicControl >();
}

CDynamicControlDebugMenuBoolean::CDynamicControlDebugMenuBoolean(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IDynamicControl(properties), mWhenEqual(Build(GetData().mWhenEqual)), mOtherwise(Build(GetData().mOtherwise)) {
  if (GetData().mAddToDebugMenu) {
    CGameGlobalObjects::ScriptingDefaultsDataManager().InsertBooleanDefault(GetData().mName, GetData().mDefault);
  }
}

CDynamicControlDebugMenuBoolean::~CDynamicControlDebugMenuBoolean() {}

TYPEDEF_CLASS_SOURCE(DynamicControlDebugMenuBoolean, 0x7b0693be)
TYPEDEF_CLASS_BUILDS(DynamicControlDebugMenuBoolean, DynamicControl)

float CDynamicControlDebugMenuBoolean::GetAnalogInput(const CFinalInput& input) const {
  const bool value = IsTrue();
  return NDynamicControlHelper::GetAnalogInput(value == GetData().mValue ? mWhenEqual : mOtherwise, input);
}

float CDynamicControlDebugMenuBoolean::GetPreviousAnalogInput(const CFinalInput& input) const {
  const bool value = IsTrue();
  return NDynamicControlHelper::GetPreviousAnalogInput(value == GetData().mValue ? mWhenEqual : mOtherwise, input);
}

bool CDynamicControlDebugMenuBoolean::GetDigitalHeldInput(const CFinalInput& input) const {
  const bool value = IsTrue();
  return NDynamicControlHelper::GetDigitalHeldInput(value == GetData().mValue ? mWhenEqual : mOtherwise, input);
}

bool CDynamicControlDebugMenuBoolean::GetDigitalPressedInput(const CFinalInput& input) const {
  const bool value = IsTrue();
  return NDynamicControlHelper::GetDigitalPressedInput(value == GetData().mValue ? mWhenEqual : mOtherwise, input);
}

bool CDynamicControlDebugMenuBoolean::GetDigitalReleasedInput(const CFinalInput& input) const {
  const bool value = IsTrue();
  return NDynamicControlHelper::GetDigitalReleasedInput(value == GetData().mValue ? mWhenEqual : mOtherwise, input);
}

IDynamicControl::EDigitalInput CDynamicControlDebugMenuBoolean::GetDigitalInput(const CFinalInput& input) const {
  const bool value = IsTrue();
  return NDynamicControlHelper::GetDigitalInput(value == GetData().mValue ? mWhenEqual : mOtherwise, input);
}

bool CDynamicControlDebugMenuBoolean::IsTrue() const {
  return CGameGlobalObjects::GetScriptingDefaultsDataManager().GetBooleanDefault(GetData().mName);
}

CDynamicControlDebugMenuBoolean::CDynamicControlDebugMenuBoolean(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties, const rstl::rc_ptr< IDynamicControl >& whenEqual,
    const rstl::rc_ptr< IDynamicControl >& otherwise)
: IDynamicControl(properties), mWhenEqual(whenEqual), mOtherwise(otherwise) {}
