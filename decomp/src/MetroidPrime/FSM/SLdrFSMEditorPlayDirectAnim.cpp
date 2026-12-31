// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorPlayDirectAnim.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorPlayDirectAnim::SLdrFSMEditorPlayDirectAnim()
: SLdrFSMEditorData(0x9f1b2819)
, mAnim(-1)
, mRate(1.0f)
, mLoop(false) {}

SLdrFSMEditorPlayDirectAnim::~SLdrFSMEditorPlayDirectAnim() {}

const SLdrFSMEditorPlayDirectAnim* SLdrFSMEditorPlayDirectAnim::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorPlayDirectAnim* >(properties.Find(0x9f1b2819));
}

SLdrFSMEditorPlayDirectAnim* LoadFSMEditorPlayDirectAnim(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorPlayDirectAnim* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorPlayDirectAnim();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf05cf980:
      to->mAnim = in.ReadInt32();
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
