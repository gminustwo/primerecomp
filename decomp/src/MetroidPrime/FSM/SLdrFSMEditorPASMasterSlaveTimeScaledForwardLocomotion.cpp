// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorPASMasterSlaveTimeScaledForwardLocomotion.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorPASMasterSlaveTimeScaledForwardLocomotion::SLdrFSMEditorPASMasterSlaveTimeScaledForwardLocomotion()
: SLdrFSMEditorData(0x86efcdc6)
, mMinSpeed(0.0625f)
, mMinWalkRate(0.25f)
, mMaxWalkRate(1.4f)
, mMinJogRate(0.0f)
, mMaxJogRate(1.6f)
, mMinRunRate(0.0f)
, mMaxRunRate(1.6f)
, mMinSprintRate(0.0f)
, mMinStateTime(0.2f)
, mMirroring(1)
, mUseAlternatives(false)
, mScaleSpeed(true)
, mNeverLoop(false) {}

SLdrFSMEditorPASMasterSlaveTimeScaledForwardLocomotion::~SLdrFSMEditorPASMasterSlaveTimeScaledForwardLocomotion() {}

const SLdrFSMEditorPASMasterSlaveTimeScaledForwardLocomotion* SLdrFSMEditorPASMasterSlaveTimeScaledForwardLocomotion::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorPASMasterSlaveTimeScaledForwardLocomotion* >(properties.Find(0x86efcdc6));
}

SLdrFSMEditorPASMasterSlaveTimeScaledForwardLocomotion* LoadFSMEditorPASMasterSlaveTimeScaledForwardLocomotion(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorPASMasterSlaveTimeScaledForwardLocomotion* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorPASMasterSlaveTimeScaledForwardLocomotion();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe6a787f1:
      to->mIdle = CFSMParameterData(in);
      break;
    case 0xd11dcb04:
      to->mWalk = CFSMParameterData(in);
      break;
    case 0xbb0331ea:
      to->mJog = CFSMParameterData(in);
      break;
    case 0x2bdc9134:
      to->mRun = CFSMParameterData(in);
      break;
    case 0x60c7815d:
      to->mSprint = CFSMParameterData(in);
      break;
    case 0x10b75e19:
      to->mSlaveIdle = CFSMParameterData(in);
      break;
    case 0x78e278d1:
      to->mSlaveWalk = CFSMParameterData(in);
      break;
    case 0xf81eb706:
      to->mSlaveJog = CFSMParameterData(in);
      break;
    case 0x427474b0:
      to->mSlaveRun = CFSMParameterData(in);
      break;
    case 0x23da07b1:
      to->mSlaveSprint = CFSMParameterData(in);
      break;
    case 0x370318a0:
      to->mMinSpeed = in.ReadReal32();
      break;
    case 0x4a5a87a1:
      to->mMinWalkRate = in.ReadReal32();
      break;
    case 0x1ba33cfc:
      to->mMaxWalkRate = in.ReadReal32();
      break;
    case 0x5be39433:
      to->mMinJogRate = in.ReadReal32();
      break;
    case 0x7c58f302:
      to->mMaxJogRate = in.ReadReal32();
      break;
    case 0x8b1073e6:
      to->mMinRunRate = in.ReadReal32();
      break;
    case 0x2c24f39f:
      to->mMaxRunRate = in.ReadReal32();
      break;
    case 0xe1bbb8b4:
      to->mMinSprintRate = in.ReadReal32();
      break;
    case 0xe0092f8a:
      to->mMinStateTime = in.ReadReal32();
      break;
    case 0x1f086d0a:
      to->mMirroring = in.ReadInt32();
      break;
    case 0x29980a2d:
      to->mUseAlternatives = in.ReadBool();
      break;
    case 0x05fd7d9a:
      to->mScaleSpeed = in.ReadBool();
      break;
    case 0x05f1b058:
      to->mNeverLoop = in.ReadBool();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
