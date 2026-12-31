// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorAutoVarFunction.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorAutoVarFunction::SLdrFSMEditorAutoVarFunction()
: SLdrFSMEditorData(0x33ea5cb6)
, mVariable(0) {}

SLdrFSMEditorAutoVarFunction::~SLdrFSMEditorAutoVarFunction() {}

const SLdrFSMEditorAutoVarFunction* SLdrFSMEditorAutoVarFunction::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorAutoVarFunction* >(properties.Find(0x33ea5cb6));
}

SLdrFSMEditorAutoVarFunction* LoadFSMEditorAutoVarFunction(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorAutoVarFunction* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorAutoVarFunction();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3593290f:
      to->mVariable = in.ReadUint32();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
