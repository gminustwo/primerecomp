// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorMasterSlaveFlyerTimeScaledForwardLocomotion.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorMasterSlaveFlyerTimeScaledForwardLocomotion::SLdrFSMEditorMasterSlaveFlyerTimeScaledForwardLocomotion()
: SLdrFSMEditorData(0xe9dc1e99)
, mIdle(-1)
, mSlow(-1)
, mMedium(-1)
, mFast(-1)
, mAscend(-1)
, mDescend(-1)
, mSlaveIdle(-1)
, mSlaveSlow(-1)
, mSlaveMedium(-1)
, mSlaveFast(-1)
, mSlaveAscend(-1)
, mSlaveDescend(-1)
, mMinSpeed(0.0625f)
, mMinSlowRate(0.25f)
, mMaxSlowRate(1.4f)
, mMinMediumRate(0.0f)
, mMaxMediumRate(1.6f)
, mMinFastRate(0.0f)
, mMinStateTime(0.2f)
, mMirroring(1)
, mUseAlternatives(false)
, x5d_(false) {}

SLdrFSMEditorMasterSlaveFlyerTimeScaledForwardLocomotion::~SLdrFSMEditorMasterSlaveFlyerTimeScaledForwardLocomotion() {}

const SLdrFSMEditorMasterSlaveFlyerTimeScaledForwardLocomotion* SLdrFSMEditorMasterSlaveFlyerTimeScaledForwardLocomotion::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorMasterSlaveFlyerTimeScaledForwardLocomotion* >(properties.Find(0xe9dc1e99));
}

SLdrFSMEditorMasterSlaveFlyerTimeScaledForwardLocomotion* LoadFSMEditorMasterSlaveFlyerTimeScaledForwardLocomotion(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorMasterSlaveFlyerTimeScaledForwardLocomotion* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorMasterSlaveFlyerTimeScaledForwardLocomotion();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe6a787f1:
      to->mIdle = in.ReadInt32();
      break;
    case 0xd11dcb04:
      to->mSlow = in.ReadInt32();
      break;
    case 0xbb0331ea:
      to->mMedium = in.ReadInt32();
      break;
    case 0x60c7815d:
      to->mFast = in.ReadInt32();
      break;
    case 0x4824eab9:
      to->mAscend = in.ReadInt32();
      break;
    case 0x4073216a:
      to->mDescend = in.ReadInt32();
      break;
    case 0x10b75e19:
      to->mSlaveIdle = in.ReadInt32();
      break;
    case 0x78e278d1:
      to->mSlaveSlow = in.ReadInt32();
      break;
    case 0xf81eb706:
      to->mSlaveMedium = in.ReadInt32();
      break;
    case 0x23da07b1:
      to->mSlaveFast = in.ReadInt32();
      break;
    case 0x3c4b6cd1:
      to->mSlaveAscend = in.ReadInt32();
      break;
    case 0xe98c92bf:
      to->mSlaveDescend = in.ReadInt32();
      break;
    case 0x370318a0:
      to->mMinSpeed = in.ReadReal32();
      break;
    case 0x4a5a87a1:
      to->mMinSlowRate = in.ReadReal32();
      break;
    case 0x1ba33cfc:
      to->mMaxSlowRate = in.ReadReal32();
      break;
    case 0x5be39433:
      to->mMinMediumRate = in.ReadReal32();
      break;
    case 0x7c58f302:
      to->mMaxMediumRate = in.ReadReal32();
      break;
    case 0xe1bbb8b4:
      to->mMinFastRate = in.ReadReal32();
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
    case 0x05f1b058:
      to->x5d_ = in.ReadBool();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
