#include "MetroidPrime/Typedefs/DynamicControl/CDynamicControlReference.hpp"

#include "MetroidPrime/NControlMapper.hpp"

// How many commands are being asked for one inside the other: more than there are would never end.
static uint sDepth;

CDynamicControlReference::CDynamicControlReference(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IDynamicControl(properties) {}

CDynamicControlReference::~CDynamicControlReference() {}

TYPEDEF_CLASS_SOURCE(DynamicControlReference, 0x7d4c0d2a)
TYPEDEF_CLASS_BUILDS(DynamicControlReference, DynamicControl)

float CDynamicControlReference::GetAnalogInput(const CFinalInput& input) const {
  const CDataEnumValue& command = GetData().mCommand;
  const uint most = NControlMapper::GetDefinedCommandCount(input);
  ++sDepth;
  const float value = sDepth < most ? NControlMapper::GetAnalogInput(command, input) : 0.f;
  --sDepth;
  return value;
}

float CDynamicControlReference::GetPreviousAnalogInput(const CFinalInput& input) const {
  const CDataEnumValue& command = GetData().mCommand;
  const uint most = NControlMapper::GetDefinedCommandCount(input);
  ++sDepth;
  const float value = sDepth < most ? NControlMapper::GetPreviousAnalogInput(command, input) : 0.f;
  --sDepth;
  return value;
}

bool CDynamicControlReference::GetDigitalHeldInput(const CFinalInput& input) const {
  const CDataEnumValue& command = GetData().mCommand;
  const uint most = NControlMapper::GetDefinedCommandCount(input);
  ++sDepth;
  const bool value = sDepth < most ? NControlMapper::GetDigitalHeldInput(command, input) : false;
  --sDepth;
  return value;
}

bool CDynamicControlReference::GetDigitalPressedInput(const CFinalInput& input) const {
  const CDataEnumValue& command = GetData().mCommand;
  const uint most = NControlMapper::GetDefinedCommandCount(input);
  ++sDepth;
  const bool value = sDepth < most ? NControlMapper::GetDigitalPressedInput(command, input) : false;
  --sDepth;
  return value;
}

bool CDynamicControlReference::GetDigitalReleasedInput(const CFinalInput& input) const {
  const CDataEnumValue& command = GetData().mCommand;
  const uint most = NControlMapper::GetDefinedCommandCount(input);
  ++sDepth;
  const bool value = sDepth < most ? NControlMapper::GetDigitalReleasedInput(command, input) : false;
  --sDepth;
  return value;
}

IDynamicControl::EDigitalInput CDynamicControlReference::GetDigitalInput(const CFinalInput& input) const {
  const CDataEnumValue& command = GetData().mCommand;
  const uint most = NControlMapper::GetDefinedCommandCount(input);
  ++sDepth;
  const EDigitalInput value = sDepth < most ? NControlMapper::GetDigitalInput(command, input) : kDI_None;
  --sDepth;
  return value;
}
