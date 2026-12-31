// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorIsAnimActive.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorIsAnimActive::SLdrFSMEditorIsAnimActive()
: SLdrFSMEditorData(0x734c7889)
, mWeight(1e+02f) {}

SLdrFSMEditorIsAnimActive::~SLdrFSMEditorIsAnimActive() {}

const SLdrFSMEditorIsAnimActive* SLdrFSMEditorIsAnimActive::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorIsAnimActive* >(properties.Find(0x734c7889));
}

SLdrFSMEditorIsAnimActive* LoadFSMEditorIsAnimActive(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorIsAnimActive* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorIsAnimActive();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x141e8a29:
      to->mParameters = CFSMParameterData(in);
      break;
    case 0x93a572fd:
      to->mWeight = in.ReadReal32();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
