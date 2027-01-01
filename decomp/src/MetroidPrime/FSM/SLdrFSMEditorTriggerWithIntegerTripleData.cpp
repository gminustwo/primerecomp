// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorTriggerWithIntegerTripleData.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorTriggerWithIntegerTripleData::SLdrFSMEditorTriggerWithIntegerTripleData()
: SLdrFSMEditorData(0xf561543d)
, xc_(0)
, x10_(0)
, x14_(0) {}

SLdrFSMEditorTriggerWithIntegerTripleData::~SLdrFSMEditorTriggerWithIntegerTripleData() {}

const SLdrFSMEditorTriggerWithIntegerTripleData* SLdrFSMEditorTriggerWithIntegerTripleData::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorTriggerWithIntegerTripleData* >(properties.Find(0xf561543d));
}

SLdrFSMEditorTriggerWithIntegerTripleData* LoadFSMEditorTriggerWithIntegerTripleData(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorTriggerWithIntegerTripleData* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorTriggerWithIntegerTripleData();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc6c34430:
      to->xc_ = in.ReadInt32();
      break;
    case 0x7cb7cfad:
      to->x10_ = in.ReadInt32();
      break;
    case 0x769325f4:
      to->x14_ = in.ReadInt32();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
