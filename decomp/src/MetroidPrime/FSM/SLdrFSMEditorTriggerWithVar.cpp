// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorTriggerWithVar.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorTriggerWithVar::SLdrFSMEditorTriggerWithVar()
: SLdrFSMEditorData(0x5c709be0)
, xc_(0) {}

SLdrFSMEditorTriggerWithVar::~SLdrFSMEditorTriggerWithVar() {}

const SLdrFSMEditorTriggerWithVar* SLdrFSMEditorTriggerWithVar::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorTriggerWithVar* >(properties.Find(0x5c709be0));
}

SLdrFSMEditorTriggerWithVar* LoadFSMEditorTriggerWithVar(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorTriggerWithVar* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorTriggerWithVar();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3593290f:
      to->xc_ = in.ReadUint32();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
