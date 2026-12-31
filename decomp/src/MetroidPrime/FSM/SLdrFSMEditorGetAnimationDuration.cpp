// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorGetAnimationDuration.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorGetAnimationDuration::SLdrFSMEditorGetAnimationDuration()
: SLdrFSMEditorData(0x0eee6783)
, mWeight(1e+02f)
, mVariable(0) {}

SLdrFSMEditorGetAnimationDuration::~SLdrFSMEditorGetAnimationDuration() {}

const SLdrFSMEditorGetAnimationDuration* SLdrFSMEditorGetAnimationDuration::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorGetAnimationDuration* >(properties.Find(0x0eee6783));
}

SLdrFSMEditorGetAnimationDuration* LoadFSMEditorGetAnimationDuration(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorGetAnimationDuration* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorGetAnimationDuration();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x141e8a29:
      to->mParameters = CFSMParameterData(in);
      break;
    case 0xb7c67cd5:
      to->mWeight = in.ReadReal32();
      break;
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
