// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithPASAnimation.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorFunctionWithPASAnimation::SLdrFSMEditorFunctionWithPASAnimation()
: SLdrFSMEditorData(0xe787f2be)
, x54_(1e+02f) {}

SLdrFSMEditorFunctionWithPASAnimation::~SLdrFSMEditorFunctionWithPASAnimation() {}

const SLdrFSMEditorFunctionWithPASAnimation* SLdrFSMEditorFunctionWithPASAnimation::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorFunctionWithPASAnimation* >(properties.Find(0xe787f2be));
}

SLdrFSMEditorFunctionWithPASAnimation* LoadFSMEditorFunctionWithPASAnimation(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorFunctionWithPASAnimation* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorFunctionWithPASAnimation();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x141e8a29:
      to->mParameters = CFSMParameterData(in);
      break;
    case 0x93a572fd:
      to->x54_ = in.ReadReal32();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
