// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorFunctionInt1Variable1Variable2.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorFunctionInt1Variable1Variable2::SLdrFSMEditorFunctionInt1Variable1Variable2()
: SLdrFSMEditorData(0xb6a08565)
, xc_(0)
, x10_(0)
, x14_(0) {}

SLdrFSMEditorFunctionInt1Variable1Variable2::~SLdrFSMEditorFunctionInt1Variable1Variable2() {}

const SLdrFSMEditorFunctionInt1Variable1Variable2* SLdrFSMEditorFunctionInt1Variable1Variable2::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorFunctionInt1Variable1Variable2* >(properties.Find(0xb6a08565));
}

SLdrFSMEditorFunctionInt1Variable1Variable2* LoadFSMEditorFunctionInt1Variable1Variable2(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorFunctionInt1Variable1Variable2* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorFunctionInt1Variable1Variable2();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9dca0ec1:
      to->xc_ = in.ReadUint32();
      break;
    case 0xc1548e82:
      to->x10_ = in.ReadUint32();
      break;
    case 0x585ddf38:
      to->x14_ = in.ReadUint32();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
