// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorRandomRangeVar.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorRandomRangeVar::SLdrFSMEditorRandomRangeVar()
: SLdrFSMEditorData(0x12e08029)
, mVariable(0)
, mMinVariable(0)
, mMaxVariable(0)
, mWhole(false) {}

SLdrFSMEditorRandomRangeVar::~SLdrFSMEditorRandomRangeVar() {}

const SLdrFSMEditorRandomRangeVar* SLdrFSMEditorRandomRangeVar::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorRandomRangeVar* >(properties.Find(0x12e08029));
}

SLdrFSMEditorRandomRangeVar* LoadFSMEditorRandomRangeVar(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorRandomRangeVar* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorRandomRangeVar();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4975cfc9:
      to->mVariable = in.ReadUint32();
      break;
    case 0x44a3471c:
      to->mMinVariable = in.ReadUint32();
      break;
    case 0x72fbfd79:
      to->mMaxVariable = in.ReadUint32();
      break;
    case 0x0c3f955b:
      to->mWhole = in.ReadBool();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
