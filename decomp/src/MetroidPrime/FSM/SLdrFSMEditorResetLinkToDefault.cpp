// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorResetLinkToDefault.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorResetLinkToDefault::SLdrFSMEditorResetLinkToDefault()
: SLdrFSMEditorData(0xd4127436)
, xc_(0) {}

SLdrFSMEditorResetLinkToDefault::~SLdrFSMEditorResetLinkToDefault() {}

const SLdrFSMEditorResetLinkToDefault* SLdrFSMEditorResetLinkToDefault::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorResetLinkToDefault* >(properties.Find(0xd4127436));
}

SLdrFSMEditorResetLinkToDefault* LoadFSMEditorResetLinkToDefault(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorResetLinkToDefault* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorResetLinkToDefault();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6961c930:
      to->xc_ = in.ReadUint32();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
