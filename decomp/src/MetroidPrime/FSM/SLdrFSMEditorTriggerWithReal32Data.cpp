// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorTriggerWithReal32Data.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorTriggerWithReal32Data::SLdrFSMEditorTriggerWithReal32Data()
: SLdrFSMEditorData(0x93a7ecc9)
, mValue(0.0f) {}

SLdrFSMEditorTriggerWithReal32Data::~SLdrFSMEditorTriggerWithReal32Data() {}

const SLdrFSMEditorTriggerWithReal32Data* SLdrFSMEditorTriggerWithReal32Data::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorTriggerWithReal32Data* >(properties.Find(0x93a7ecc9));
}

SLdrFSMEditorTriggerWithReal32Data* LoadFSMEditorTriggerWithReal32Data(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorTriggerWithReal32Data* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorTriggerWithReal32Data();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x234988cf:
      to->mValue = in.ReadReal32();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
