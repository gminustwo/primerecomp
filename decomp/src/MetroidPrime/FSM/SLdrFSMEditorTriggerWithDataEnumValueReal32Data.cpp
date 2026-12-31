// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorTriggerWithDataEnumValueReal32Data.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorTriggerWithDataEnumValueReal32Data::SLdrFSMEditorTriggerWithDataEnumValueReal32Data()
: SLdrFSMEditorData(0x36a3fdaf)
, x10_(0.0f) {}

SLdrFSMEditorTriggerWithDataEnumValueReal32Data::~SLdrFSMEditorTriggerWithDataEnumValueReal32Data() {}

const SLdrFSMEditorTriggerWithDataEnumValueReal32Data* SLdrFSMEditorTriggerWithDataEnumValueReal32Data::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorTriggerWithDataEnumValueReal32Data* >(properties.Find(0x36a3fdaf));
}

SLdrFSMEditorTriggerWithDataEnumValueReal32Data* LoadFSMEditorTriggerWithDataEnumValueReal32Data(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorTriggerWithDataEnumValueReal32Data* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorTriggerWithDataEnumValueReal32Data();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0f5cbbfc:
      to->xc_ = CDataEnumValue(in);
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
