// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithIntegerData.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorFunctionWithIntegerData::SLdrFSMEditorFunctionWithIntegerData()
: SLdrFSMEditorData(0x5aa162c2)
, xc_(0) {}

SLdrFSMEditorFunctionWithIntegerData::~SLdrFSMEditorFunctionWithIntegerData() {}

const SLdrFSMEditorFunctionWithIntegerData* SLdrFSMEditorFunctionWithIntegerData::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorFunctionWithIntegerData* >(properties.Find(0x5aa162c2));
}

SLdrFSMEditorFunctionWithIntegerData* LoadFSMEditorFunctionWithIntegerData(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorFunctionWithIntegerData* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorFunctionWithIntegerData();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x234988cf:
      to->xc_ = in.ReadInt32();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
