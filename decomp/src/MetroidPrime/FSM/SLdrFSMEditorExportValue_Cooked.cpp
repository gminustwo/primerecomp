// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorExportValue_Cooked.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorExportValue_Cooked::SLdrFSMEditorExportValue_Cooked()
: SLdrFSMEditorData(0x65f276dd)
, xc_(0)
, x10_(0) {}

SLdrFSMEditorExportValue_Cooked::~SLdrFSMEditorExportValue_Cooked() {}

const SLdrFSMEditorExportValue_Cooked* SLdrFSMEditorExportValue_Cooked::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorExportValue_Cooked* >(properties.Find(0x65f276dd));
}

SLdrFSMEditorExportValue_Cooked* LoadFSMEditorExportValue_Cooked(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorExportValue_Cooked* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorExportValue_Cooked();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3593290f:
      to->xc_ = in.ReadUint32();
      break;
    case 0x72f389b6:
      to->x10_ = in.ReadUint32();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
