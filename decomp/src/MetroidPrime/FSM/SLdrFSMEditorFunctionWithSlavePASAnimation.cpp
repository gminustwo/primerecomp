// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithSlavePASAnimation.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorFunctionWithSlavePASAnimation::SLdrFSMEditorFunctionWithSlavePASAnimation()
: SLdrFSMEditorData(0xdb80097e)
, x54_(1e+02f) {}

SLdrFSMEditorFunctionWithSlavePASAnimation::~SLdrFSMEditorFunctionWithSlavePASAnimation() {}

const SLdrFSMEditorFunctionWithSlavePASAnimation* SLdrFSMEditorFunctionWithSlavePASAnimation::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorFunctionWithSlavePASAnimation* >(properties.Find(0xdb80097e));
}

SLdrFSMEditorFunctionWithSlavePASAnimation* LoadFSMEditorFunctionWithSlavePASAnimation(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorFunctionWithSlavePASAnimation* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorFunctionWithSlavePASAnimation();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb1eed2d4:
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
