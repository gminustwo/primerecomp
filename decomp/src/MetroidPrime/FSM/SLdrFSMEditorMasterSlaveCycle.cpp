// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorMasterSlaveCycle.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorMasterSlaveCycle::SLdrFSMEditorMasterSlaveCycle()
: SLdrFSMEditorData(0xa1987308)
, mEnter(-1)
, mCycle(-1)
, mExit(-1)
, mSlaveEnter(-1)
, mSlaveCycle(-1)
, mSlaveExit(-1)
, mFaceDirection(false)
, x25_(false)
, mMirroring(1)
, mBreakWhenOver(false) {}

SLdrFSMEditorMasterSlaveCycle::~SLdrFSMEditorMasterSlaveCycle() {}

const SLdrFSMEditorMasterSlaveCycle* SLdrFSMEditorMasterSlaveCycle::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorMasterSlaveCycle* >(properties.Find(0xa1987308));
}

SLdrFSMEditorMasterSlaveCycle* LoadFSMEditorMasterSlaveCycle(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorMasterSlaveCycle* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorMasterSlaveCycle();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7742c230:
      to->mEnter = in.ReadInt32();
      break;
    case 0x7eb4d3cd:
      to->mCycle = in.ReadInt32();
      break;
    case 0xc885355f:
      to->mExit = in.ReadInt32();
      break;
    case 0x81521bd8:
      to->mSlaveEnter = in.ReadInt32();
      break;
    case 0x88a40a25:
      to->mSlaveCycle = in.ReadInt32();
      break;
    case 0x617a868a:
      to->mSlaveExit = in.ReadInt32();
      break;
    case 0x527c1054:
      to->mFaceDirection = in.ReadBool();
      break;
    case 0x8caf7318:
      to->x25_ = in.ReadBool();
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
