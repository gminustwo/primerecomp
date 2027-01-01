// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorHasPASAnimation.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorHasPASAnimation::SLdrFSMEditorHasPASAnimation()
: SLdrFSMEditorData(0xab86864e)
, mWeight(1e+02f) {}

SLdrFSMEditorHasPASAnimation::~SLdrFSMEditorHasPASAnimation() {}

const SLdrFSMEditorHasPASAnimation* SLdrFSMEditorHasPASAnimation::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorHasPASAnimation* >(properties.Find(0xab86864e));
}

SLdrFSMEditorHasPASAnimation* LoadFSMEditorHasPASAnimation(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorHasPASAnimation* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorHasPASAnimation();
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
