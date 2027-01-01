// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorPlayAnim.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorPlayAnim::SLdrFSMEditorPlayAnim()
: SLdrFSMEditorData(0x525abff9)
, mRate(1.0f)
, mLoop(false) {}

SLdrFSMEditorPlayAnim::~SLdrFSMEditorPlayAnim() {}

const SLdrFSMEditorPlayAnim* SLdrFSMEditorPlayAnim::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorPlayAnim* >(properties.Find(0x525abff9));
}

SLdrFSMEditorPlayAnim* LoadFSMEditorPlayAnim(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorPlayAnim* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorPlayAnim();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x141e8a29:
      to->mParameters = CFSMParameterData(in);
      break;
    case 0x412c7b7f:
      to->mRate = in.ReadReal32();
      break;
    case 0xa3e3d0a2:
      to->mLoop = in.ReadBool();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
