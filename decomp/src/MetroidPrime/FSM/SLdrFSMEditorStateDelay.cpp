// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorStateDelay.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorStateDelay::SLdrFSMEditorStateDelay()
: SLdrFSMEditorData(0x0a3faa6d)
, mDelay(0.0f) {}

SLdrFSMEditorStateDelay::~SLdrFSMEditorStateDelay() {}

const SLdrFSMEditorStateDelay* SLdrFSMEditorStateDelay::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorStateDelay* >(properties.Find(0x0a3faa6d));
}

SLdrFSMEditorStateDelay* LoadFSMEditorStateDelay(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorStateDelay* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorStateDelay();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x234988cf:
      to->mDelay = in.ReadReal32();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
