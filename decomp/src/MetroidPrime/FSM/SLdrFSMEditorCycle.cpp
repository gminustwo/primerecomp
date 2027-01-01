// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorCycle.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorCycle::SLdrFSMEditorCycle()
: SLdrFSMEditorData(0x8eb80168)
, mEnter(-1)
, mCycle(-1)
, mExit(-1)
, mFaceDirection(false)
, x19_(false)
, mMirroring(1)
, mBreakWhenOver(false) {}

SLdrFSMEditorCycle::~SLdrFSMEditorCycle() {}

const SLdrFSMEditorCycle* SLdrFSMEditorCycle::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorCycle* >(properties.Find(0x8eb80168));
}

SLdrFSMEditorCycle* LoadFSMEditorCycle(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorCycle* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorCycle();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x874e1095:
      to->mEnter = in.ReadInt32();
      break;
    case 0x8eb80168:
      to->mCycle = in.ReadInt32();
      break;
    case 0xcbc4d4cf:
      to->mExit = in.ReadInt32();
      break;
    case 0x527c1054:
      to->mFaceDirection = in.ReadBool();
      break;
    case 0x8caf7318:
      to->x19_ = in.ReadBool();
      break;
    case 0x1f086d0a:
      to->mMirroring = in.ReadInt32();
      break;
    case 0x00bd8d35:
      to->mBreakWhenOver = in.ReadBool();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
