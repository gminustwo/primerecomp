// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorImportValue_Cooked.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorImportValue_Cooked::SLdrFSMEditorImportValue_Cooked()
: SLdrFSMEditorData(0x9af47a26)
, xc_(0)
, x10_(0) {}

SLdrFSMEditorImportValue_Cooked::~SLdrFSMEditorImportValue_Cooked() {}

const SLdrFSMEditorImportValue_Cooked* SLdrFSMEditorImportValue_Cooked::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorImportValue_Cooked* >(properties.Find(0x9af47a26));
}

SLdrFSMEditorImportValue_Cooked* LoadFSMEditorImportValue_Cooked(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorImportValue_Cooked* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorImportValue_Cooked();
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
