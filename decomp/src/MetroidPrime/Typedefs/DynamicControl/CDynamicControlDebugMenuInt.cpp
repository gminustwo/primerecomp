#include "MetroidPrime/Typedefs/DynamicControl/CDynamicControlDebugMenuInt.hpp"

#include "MetroidPrime/CGameGlobalObjects.hpp"
#include "MetroidPrime/NDynamicControlHelper.hpp"
#include "MetroidPrime/NScriptingDefaults.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDebugMenuDataInt.hpp"

static rstl::rc_ptr< IDynamicControl > Build(const rstl::rc_ptr< STypedefInterfaceProperties >& properties) {
  const rstl::auto_ptr< IDynamicControl > control =
      IDynamicControl::BuildFromScriptData(reinterpret_cast< const rstl::rc_ptr< SLdrIDynamicControl >& >(properties));
  return control.owns() ? rstl::rc_ptr< IDynamicControl >(control.release()) : rstl::rc_ptr< IDynamicControl >();
}

CDynamicControlDebugMenuInt::CDynamicControlDebugMenuInt(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IDynamicControl(properties), mWhenEqual(Build(GetData().mWhenEqual)), mOtherwise(Build(GetData().mOtherwise)) {
  if (GetData().mAddToDebugMenu && GetData().mMenuData) {
    CGameGlobalObjects::ScriptingDefaultsDataManager().InsertIntegerDefault(GetData().mName,
                                                                            GetData().mMenuData->mDefault);
  }
}

CDynamicControlDebugMenuInt::~CDynamicControlDebugMenuInt() {}

TYPEDEF_CLASS_SOURCE(DynamicControlDebugMenuInt, 0x0b3a8923)
TYPEDEF_CLASS_BUILDS(DynamicControlDebugMenuInt, DynamicControl)

float CDynamicControlDebugMenuInt::GetAnalogInput(const CFinalInput& input) const {
  return NDynamicControlHelper::GetAnalogInput(IsTrue() ? mWhenEqual : mOtherwise, input);
}

float CDynamicControlDebugMenuInt::GetPreviousAnalogInput(const CFinalInput& input) const {
  return NDynamicControlHelper::GetPreviousAnalogInput(IsTrue() ? mWhenEqual : mOtherwise, input);
}

bool CDynamicControlDebugMenuInt::GetDigitalHeldInput(const CFinalInput& input) const {
  return NDynamicControlHelper::GetDigitalHeldInput(IsTrue() ? mWhenEqual : mOtherwise, input);
}

bool CDynamicControlDebugMenuInt::GetDigitalPressedInput(const CFinalInput& input) const {
  return NDynamicControlHelper::GetDigitalPressedInput(IsTrue() ? mWhenEqual : mOtherwise, input);
}

bool CDynamicControlDebugMenuInt::GetDigitalReleasedInput(const CFinalInput& input) const {
  return NDynamicControlHelper::GetDigitalReleasedInput(IsTrue() ? mWhenEqual : mOtherwise, input);
}

IDynamicControl::EDigitalInput CDynamicControlDebugMenuInt::GetDigitalInput(const CFinalInput& input) const {
  return NDynamicControlHelper::GetDigitalInput(IsTrue() ? mWhenEqual : mOtherwise, input);
}

bool CDynamicControlDebugMenuInt::IsTrue() const { return GetValue() == int(GetData().mValue); }

int CDynamicControlDebugMenuInt::GetValue() const {
  return CGameGlobalObjects::GetScriptingDefaultsDataManager().GetIntegerDefault(GetData().mName);
}

CDynamicControlDebugMenuInt::CDynamicControlDebugMenuInt(const rstl::rc_ptr< STypedefInterfaceProperties >& properties,
                                                         const rstl::rc_ptr< IDynamicControl >& whenEqual,
                                                         const rstl::rc_ptr< IDynamicControl >& otherwise)
: IDynamicControl(properties), mWhenEqual(whenEqual), mOtherwise(otherwise) {}
