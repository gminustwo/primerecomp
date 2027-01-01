// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorDebugMessageVar2.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorDebugMessageVar2::SLdrFSMEditorDebugMessageVar2()
: SLdrFSMEditorData(0xd4bc3d87)
, xc_(true)
, x28_(0)
, x2c_(0) {}

SLdrFSMEditorDebugMessageVar2::~SLdrFSMEditorDebugMessageVar2() {}

const SLdrFSMEditorDebugMessageVar2* SLdrFSMEditorDebugMessageVar2::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorDebugMessageVar2* >(properties.Find(0xd4bc3d87));
}

SLdrFSMEditorDebugMessageVar2* LoadFSMEditorDebugMessageVar2(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorDebugMessageVar2* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorDebugMessageVar2();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xbe6281fb:
      to->xc_ = in.ReadBool();
      break;
    case 0x234988cf:
      in.SkipAhead(in.ReadInt32());
      break;
    case 0xc1548e82:
      to->x28_ = in.ReadUint32();
      break;
    case 0x585ddf38:
      to->x2c_ = in.ReadUint32();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
