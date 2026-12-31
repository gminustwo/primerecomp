// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorStopAnim.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorStopAnim::SLdrFSMEditorStopAnim()
: SLdrFSMEditorData(0xbffe69b2) {}

SLdrFSMEditorStopAnim::~SLdrFSMEditorStopAnim() {}

const SLdrFSMEditorStopAnim* SLdrFSMEditorStopAnim::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorStopAnim* >(properties.Find(0xbffe69b2));
}

SLdrFSMEditorStopAnim* LoadFSMEditorStopAnim(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorStopAnim* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorStopAnim();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x141e8a29:
      to->mParameters = CFSMParameterData(in);
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
