// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorResetEventToDefault.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorResetEventToDefault::SLdrFSMEditorResetEventToDefault()
: SLdrFSMEditorData(0xf12ec90c)
, xc_(0) {}

SLdrFSMEditorResetEventToDefault::~SLdrFSMEditorResetEventToDefault() {}

const SLdrFSMEditorResetEventToDefault* SLdrFSMEditorResetEventToDefault::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorResetEventToDefault* >(properties.Find(0xf12ec90c));
}

SLdrFSMEditorResetEventToDefault* LoadFSMEditorResetEventToDefault(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorResetEventToDefault* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorResetEventToDefault();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0590da5c:
      to->xc_ = in.ReadUint32();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
