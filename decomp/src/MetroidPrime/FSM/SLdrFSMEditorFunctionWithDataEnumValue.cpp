// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithDataEnumValue.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorFunctionWithDataEnumValue::SLdrFSMEditorFunctionWithDataEnumValue()
: SLdrFSMEditorData(0x61c42463) {}

SLdrFSMEditorFunctionWithDataEnumValue::~SLdrFSMEditorFunctionWithDataEnumValue() {}

const SLdrFSMEditorFunctionWithDataEnumValue* SLdrFSMEditorFunctionWithDataEnumValue::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorFunctionWithDataEnumValue* >(properties.Find(0x61c42463));
}

SLdrFSMEditorFunctionWithDataEnumValue* LoadFSMEditorFunctionWithDataEnumValue(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorFunctionWithDataEnumValue* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorFunctionWithDataEnumValue();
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
