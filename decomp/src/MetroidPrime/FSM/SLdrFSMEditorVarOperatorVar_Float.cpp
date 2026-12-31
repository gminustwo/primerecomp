// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorVarOperatorVar_Float.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorVarOperatorVar_Float::SLdrFSMEditorVarOperatorVar_Float()
: SLdrFSMEditorData(0x7f2695fd)
, xc_(0.0f)
, x10_(0.0f) {}

SLdrFSMEditorVarOperatorVar_Float::~SLdrFSMEditorVarOperatorVar_Float() {}

const SLdrFSMEditorVarOperatorVar_Float* SLdrFSMEditorVarOperatorVar_Float::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorVarOperatorVar_Float* >(properties.Find(0x7f2695fd));
}

SLdrFSMEditorVarOperatorVar_Float* LoadFSMEditorVarOperatorVar_Float(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorVarOperatorVar_Float* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorVarOperatorVar_Float();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5b433aff:
      to->xc_ = in.ReadReal32();
      break;
    case 0x9de6f2ca:
      to->x10_ = in.ReadReal32();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
