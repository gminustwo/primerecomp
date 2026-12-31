// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorDebugMessageVar1.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorDebugMessageVar1::SLdrFSMEditorDebugMessageVar1()
: SLdrFSMEditorData(0x4db56c3d)
, xc_(true)
, x28_(0) {}

SLdrFSMEditorDebugMessageVar1::~SLdrFSMEditorDebugMessageVar1() {}

const SLdrFSMEditorDebugMessageVar1* SLdrFSMEditorDebugMessageVar1::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorDebugMessageVar1* >(properties.Find(0x4db56c3d));
}

SLdrFSMEditorDebugMessageVar1* LoadFSMEditorDebugMessageVar1(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorDebugMessageVar1* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorDebugMessageVar1();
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
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
