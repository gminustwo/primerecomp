// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorStopDirectAnim.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorStopDirectAnim::SLdrFSMEditorStopDirectAnim()
: SLdrFSMEditorData(0x9f0295ee)
, mAnim(-1) {}

SLdrFSMEditorStopDirectAnim::~SLdrFSMEditorStopDirectAnim() {}

const SLdrFSMEditorStopDirectAnim* SLdrFSMEditorStopDirectAnim::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorStopDirectAnim* >(properties.Find(0x9f0295ee));
}

SLdrFSMEditorStopDirectAnim* LoadFSMEditorStopDirectAnim(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorStopDirectAnim* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorStopDirectAnim();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf05cf980:
      to->mAnim = in.ReadInt32();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
