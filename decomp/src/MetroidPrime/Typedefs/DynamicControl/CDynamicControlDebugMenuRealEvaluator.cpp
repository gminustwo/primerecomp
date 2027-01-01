#include "MetroidPrime/Typedefs/DynamicControl/CDynamicControlDebugMenuRealEvaluator.hpp"

#include "MetroidPrime/CGameGlobalObjects.hpp"
#include "MetroidPrime/NDynamicControlHelper.hpp"
#include "MetroidPrime/NScriptingDefaults.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDebugMenuDataReal.hpp"

static rstl::rc_ptr< IDynamicControl > Build(const rstl::rc_ptr< STypedefInterfaceProperties >& properties) {
  const rstl::auto_ptr< IDynamicControl > control =
      IDynamicControl::BuildFromScriptData(reinterpret_cast< const rstl::rc_ptr< SLdrIDynamicControl >& >(properties));
  return control.owns() ? rstl::rc_ptr< IDynamicControl >(control.release()) : rstl::rc_ptr< IDynamicControl >();
}

CDynamicControlDebugMenuRealEvaluator::CDynamicControlDebugMenuRealEvaluator(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IDynamicControl(properties), mControl(Build(GetData().mControl)) {
  if (GetData().mAddToDebugMenu && GetData().mMenuData) {
    CGameGlobalObjects::ScriptingDefaultsDataManager().InsertRealDefault(GetData().mName,
                                                                         GetData().mMenuData->mDefault);
  }
}

CDynamicControlDebugMenuRealEvaluator::~CDynamicControlDebugMenuRealEvaluator() {}

TYPEDEF_CLASS_SOURCE(DynamicControlDebugMenuRealEvaluator, 0x5861dfec)
TYPEDEF_CLASS_BUILDS(DynamicControlDebugMenuRealEvaluator, DynamicControl)

float CDynamicControlDebugMenuRealEvaluator::GetAnalogInput(const CFinalInput& input) const {
  const float value = NDynamicControlHelper::GetAnalogInput(mControl, input);
  return value > GetValue() ? 0.f : 1.f;
}

float CDynamicControlDebugMenuRealEvaluator::GetPreviousAnalogInput(const CFinalInput& input) const {
  const float value = NDynamicControlHelper::GetPreviousAnalogInput(mControl, input);
  return value > GetValue() ? 0.f : 1.f;
}

bool CDynamicControlDebugMenuRealEvaluator::GetDigitalHeldInput(const CFinalInput& input) const {
  const float value = NDynamicControlHelper::GetAnalogInput(mControl, input);
  return value > GetValue();
}

bool CDynamicControlDebugMenuRealEvaluator::GetDigitalPressedInput(const CFinalInput& input) const {
  // Both are the previous one, so this is never true.
  const float previous = NDynamicControlHelper::GetPreviousAnalogInput(mControl, input);
  const float now = NDynamicControlHelper::GetPreviousAnalogInput(mControl, input);
  const bool was = previous > GetValue();
  const bool is = now > GetValue();
  return !was && is;
}

bool CDynamicControlDebugMenuRealEvaluator::GetDigitalReleasedInput(const CFinalInput& input) const {
  // Both are the previous one, so this is never true.
  const float previous = NDynamicControlHelper::GetPreviousAnalogInput(mControl, input);
  const float now = NDynamicControlHelper::GetPreviousAnalogInput(mControl, input);
  const bool was = previous > GetValue();
  const bool is = now > GetValue();
  return was && !is;
}

IDynamicControl::EDigitalInput CDynamicControlDebugMenuRealEvaluator::GetDigitalInput(const CFinalInput& input) const {
  const float previous = NDynamicControlHelper::GetPreviousAnalogInput(mControl, input);
  const float now = NDynamicControlHelper::GetAnalogInput(mControl, input);
  const bool was = previous > GetValue();
  const bool is = now > GetValue();
  if (is) {
    return was ? kDI_Held : kDI_Pressed;
  }
  return was ? kDI_Released : kDI_None;
}

float CDynamicControlDebugMenuRealEvaluator::GetValue() const {
  return CGameGlobalObjects::GetScriptingDefaultsDataManager().GetRealDefault(GetData().mName);
}

CDynamicControlDebugMenuRealEvaluator::CDynamicControlDebugMenuRealEvaluator(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties, const rstl::rc_ptr< IDynamicControl >& control)
: IDynamicControl(properties), mControl(control) {}
