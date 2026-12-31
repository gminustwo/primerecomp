// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorTriggerWithDataEnumValue.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorTriggerWithDataEnumValue::SLdrFSMEditorTriggerWithDataEnumValue()
: SLdrFSMEditorData(0x7406e2b9) {}

SLdrFSMEditorTriggerWithDataEnumValue::~SLdrFSMEditorTriggerWithDataEnumValue() {}

const SLdrFSMEditorTriggerWithDataEnumValue* SLdrFSMEditorTriggerWithDataEnumValue::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorTriggerWithDataEnumValue* >(properties.Find(0x7406e2b9));
}

SLdrFSMEditorTriggerWithDataEnumValue* LoadFSMEditorTriggerWithDataEnumValue(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorTriggerWithDataEnumValue* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorTriggerWithDataEnumValue();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0f5cbbfc:
      to->xc_ = CDataEnumValue(in);
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
