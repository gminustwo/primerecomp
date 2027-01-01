// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithIntegerTripleData.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorFunctionWithIntegerTripleData::SLdrFSMEditorFunctionWithIntegerTripleData()
: SLdrFSMEditorData(0xbdbbb615)
, xc_(0)
, x10_(0)
, x14_(0) {}

SLdrFSMEditorFunctionWithIntegerTripleData::~SLdrFSMEditorFunctionWithIntegerTripleData() {}

const SLdrFSMEditorFunctionWithIntegerTripleData* SLdrFSMEditorFunctionWithIntegerTripleData::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorFunctionWithIntegerTripleData* >(properties.Find(0xbdbbb615));
}

SLdrFSMEditorFunctionWithIntegerTripleData* LoadFSMEditorFunctionWithIntegerTripleData(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorFunctionWithIntegerTripleData* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorFunctionWithIntegerTripleData();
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
