// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorResetValueToDefault.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorResetValueToDefault::SLdrFSMEditorResetValueToDefault()
: SLdrFSMEditorData(0xfa9be3f1)
, xc_(0) {}

SLdrFSMEditorResetValueToDefault::~SLdrFSMEditorResetValueToDefault() {}

const SLdrFSMEditorResetValueToDefault* SLdrFSMEditorResetValueToDefault::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorResetValueToDefault* >(properties.Find(0xfa9be3f1));
}

SLdrFSMEditorResetValueToDefault* LoadFSMEditorResetValueToDefault(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorResetValueToDefault* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorResetValueToDefault();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3593290f:
      to->xc_ = in.ReadUint32();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
