// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorTriggerWithIntegerReal32Data.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorTriggerWithIntegerReal32Data::SLdrFSMEditorTriggerWithIntegerReal32Data()
: SLdrFSMEditorData(0x34ae4f34)
, xc_(0.0f)
, x10_(0.0f) {}

SLdrFSMEditorTriggerWithIntegerReal32Data::~SLdrFSMEditorTriggerWithIntegerReal32Data() {}

const SLdrFSMEditorTriggerWithIntegerReal32Data* SLdrFSMEditorTriggerWithIntegerReal32Data::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorTriggerWithIntegerReal32Data* >(properties.Find(0x34ae4f34));
}

SLdrFSMEditorTriggerWithIntegerReal32Data* LoadFSMEditorTriggerWithIntegerReal32Data(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorTriggerWithIntegerReal32Data* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorTriggerWithIntegerReal32Data();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xfda10112:
      to->xc_ = in.ReadReal32();
      break;
    case 0x85955c95:
      to->x10_ = in.ReadReal32();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
