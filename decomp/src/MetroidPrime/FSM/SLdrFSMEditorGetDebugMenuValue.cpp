// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorGetDebugMenuValue.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorGetDebugMenuValue::SLdrFSMEditorGetDebugMenuValue()
: SLdrFSMEditorData(0x9a369b43)
, mVariable(0)
, mDefaultVariable(0) {}

SLdrFSMEditorGetDebugMenuValue::~SLdrFSMEditorGetDebugMenuValue() {}

const SLdrFSMEditorGetDebugMenuValue* SLdrFSMEditorGetDebugMenuValue::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorGetDebugMenuValue* >(properties.Find(0x9a369b43));
}

SLdrFSMEditorGetDebugMenuValue* LoadFSMEditorGetDebugMenuValue(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorGetDebugMenuValue* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorGetDebugMenuValue();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5499dbce:
      in.SkipAhead(in.ReadInt32());
      break;
    case 0x4975cfc9:
      to->mVariable = in.ReadUint32();
      break;
    case 0xc27dac7b:
      to->mDefaultVariable = in.ReadUint32();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
