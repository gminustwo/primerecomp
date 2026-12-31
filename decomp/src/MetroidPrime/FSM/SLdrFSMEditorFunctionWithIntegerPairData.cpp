// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithIntegerPairData.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorFunctionWithIntegerPairData::SLdrFSMEditorFunctionWithIntegerPairData()
: SLdrFSMEditorData(0xe7c94c06)
, xc_(0)
, x10_(0) {}

SLdrFSMEditorFunctionWithIntegerPairData::~SLdrFSMEditorFunctionWithIntegerPairData() {}

const SLdrFSMEditorFunctionWithIntegerPairData* SLdrFSMEditorFunctionWithIntegerPairData::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorFunctionWithIntegerPairData* >(properties.Find(0xe7c94c06));
}

SLdrFSMEditorFunctionWithIntegerPairData* LoadFSMEditorFunctionWithIntegerPairData(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorFunctionWithIntegerPairData* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorFunctionWithIntegerPairData();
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
