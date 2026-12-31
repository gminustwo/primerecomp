// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorPASMasterSlaveCycle.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorPASMasterSlaveCycle::SLdrFSMEditorPASMasterSlaveCycle()
: SLdrFSMEditorData(0x8533479c)
, mFaceDirection(false)
, x1bd_(false)
, mMirroring(1)
, mBreakWhenOver(false) {}

SLdrFSMEditorPASMasterSlaveCycle::~SLdrFSMEditorPASMasterSlaveCycle() {}

const SLdrFSMEditorPASMasterSlaveCycle* SLdrFSMEditorPASMasterSlaveCycle::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorPASMasterSlaveCycle* >(properties.Find(0x8533479c));
}

SLdrFSMEditorPASMasterSlaveCycle* LoadFSMEditorPASMasterSlaveCycle(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorPASMasterSlaveCycle* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorPASMasterSlaveCycle();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7742c230:
      to->mEnter = CFSMParameterData(in);
      break;
    case 0x7eb4d3cd:
      to->mCycle = CFSMParameterData(in);
      break;
    case 0xc885355f:
      to->mExit = CFSMParameterData(in);
      break;
    case 0x81521bd8:
      to->mSlaveEnter = CFSMParameterData(in);
      break;
    case 0x88a40a25:
      to->mSlaveCycle = CFSMParameterData(in);
      break;
    case 0x617a868a:
      to->mSlaveExit = CFSMParameterData(in);
      break;
    case 0x527c1054:
      to->mFaceDirection = in.ReadBool();
      break;
    case 0x8caf7318:
      to->x1bd_ = in.ReadBool();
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
