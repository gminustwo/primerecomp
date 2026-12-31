// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorAutoVarRandomRange.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorAutoVarRandomRange::SLdrFSMEditorAutoVarRandomRange()
: SLdrFSMEditorData(0x071a6cb3)
, mVariable(0)
, mMin(0.0f)
, mMax(0.0f)
, mWhole(false) {}

SLdrFSMEditorAutoVarRandomRange::~SLdrFSMEditorAutoVarRandomRange() {}

const SLdrFSMEditorAutoVarRandomRange* SLdrFSMEditorAutoVarRandomRange::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorAutoVarRandomRange* >(properties.Find(0x071a6cb3));
}

SLdrFSMEditorAutoVarRandomRange* LoadFSMEditorAutoVarRandomRange(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorAutoVarRandomRange* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorAutoVarRandomRange();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3593290f:
      to->mVariable = in.ReadUint32();
      break;
    case 0x44a3471c:
      to->mMin = in.ReadReal32();
      break;
    case 0x72fbfd79:
      to->mMax = in.ReadReal32();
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
