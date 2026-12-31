// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithReal32Data.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorFunctionWithReal32Data::SLdrFSMEditorFunctionWithReal32Data()
: SLdrFSMEditorData(0xf4e73f72)
, xc_(0.0f) {}

SLdrFSMEditorFunctionWithReal32Data::~SLdrFSMEditorFunctionWithReal32Data() {}

const SLdrFSMEditorFunctionWithReal32Data* SLdrFSMEditorFunctionWithReal32Data::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorFunctionWithReal32Data* >(properties.Find(0xf4e73f72));
}

SLdrFSMEditorFunctionWithReal32Data* LoadFSMEditorFunctionWithReal32Data(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorFunctionWithReal32Data* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorFunctionWithReal32Data();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x234988cf:
      to->xc_ = in.ReadReal32();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
