// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorDistBetween.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorDistBetween::SLdrFSMEditorDistBetween()
: SLdrFSMEditorData(0xb3a4955b)
, xc_(0)
, x10_(0)
, x14_(0)
, x18_(true) {}

SLdrFSMEditorDistBetween::~SLdrFSMEditorDistBetween() {}

const SLdrFSMEditorDistBetween* SLdrFSMEditorDistBetween::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorDistBetween* >(properties.Find(0xb3a4955b));
}

SLdrFSMEditorDistBetween* LoadFSMEditorDistBetween(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorDistBetween* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorDistBetween();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3593290f:
      to->xc_ = in.ReadUint32();
      break;
    case 0x73aee50a:
      to->x10_ = in.ReadUint32();
      break;
    case 0xeaa7b4b0:
      to->x14_ = in.ReadUint32();
      break;
    case 0x74e1f580:
      to->x18_ = in.ReadBool();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
