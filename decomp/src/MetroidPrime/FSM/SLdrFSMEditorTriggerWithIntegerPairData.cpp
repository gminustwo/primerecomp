// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorTriggerWithIntegerPairData.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorTriggerWithIntegerPairData::SLdrFSMEditorTriggerWithIntegerPairData()
: SLdrFSMEditorData(0xee1913d4)
, xc_(0)
, x10_(0) {}

SLdrFSMEditorTriggerWithIntegerPairData::~SLdrFSMEditorTriggerWithIntegerPairData() {}

const SLdrFSMEditorTriggerWithIntegerPairData* SLdrFSMEditorTriggerWithIntegerPairData::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorTriggerWithIntegerPairData* >(properties.Find(0xee1913d4));
}

SLdrFSMEditorTriggerWithIntegerPairData* LoadFSMEditorTriggerWithIntegerPairData(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorTriggerWithIntegerPairData* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorTriggerWithIntegerPairData();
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
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
