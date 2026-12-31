// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorStateDelayVar.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorStateDelayVar::SLdrFSMEditorStateDelayVar()
: SLdrFSMEditorData(0x085d39d3)
, mVariable(0) {}

SLdrFSMEditorStateDelayVar::~SLdrFSMEditorStateDelayVar() {}

const SLdrFSMEditorStateDelayVar* SLdrFSMEditorStateDelayVar::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorStateDelayVar* >(properties.Find(0x085d39d3));
}

SLdrFSMEditorStateDelayVar* LoadFSMEditorStateDelayVar(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorStateDelayVar* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorStateDelayVar();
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
