// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorPASMasterSlaveFlyerTimeScaledForwardLocomotion.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorPASMasterSlaveFlyerTimeScaledForwardLocomotion::SLdrFSMEditorPASMasterSlaveFlyerTimeScaledForwardLocomotion()
: SLdrFSMEditorData(0xd4fec95b)
, mMinSpeed(0.0625f)
, mMinSlowRate(0.25f)
, mMaxSlowRate(1.4f)
, mMinMediumRate(0.0f)
, mMaxMediumRate(1.6f)
, mMinFastRate(0.0f)
, mMinStateTime(0.2f)
, mMirroring(1)
, mUseAlternatives(false)
, x38d_(false) {}

SLdrFSMEditorPASMasterSlaveFlyerTimeScaledForwardLocomotion::~SLdrFSMEditorPASMasterSlaveFlyerTimeScaledForwardLocomotion() {}

const SLdrFSMEditorPASMasterSlaveFlyerTimeScaledForwardLocomotion* SLdrFSMEditorPASMasterSlaveFlyerTimeScaledForwardLocomotion::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorPASMasterSlaveFlyerTimeScaledForwardLocomotion* >(properties.Find(0xd4fec95b));
}

SLdrFSMEditorPASMasterSlaveFlyerTimeScaledForwardLocomotion* LoadFSMEditorPASMasterSlaveFlyerTimeScaledForwardLocomotion(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorPASMasterSlaveFlyerTimeScaledForwardLocomotion* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorPASMasterSlaveFlyerTimeScaledForwardLocomotion();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe6a787f1:
      to->mIdle = CFSMParameterData(in);
      break;
    case 0xd11dcb04:
      to->mSlow = CFSMParameterData(in);
      break;
    case 0xbb0331ea:
      to->mMedium = CFSMParameterData(in);
      break;
    case 0x60c7815d:
      to->mFast = CFSMParameterData(in);
      break;
    case 0x4824eab9:
      to->mAscend = CFSMParameterData(in);
      break;
    case 0x4073216a:
      to->mDescend = CFSMParameterData(in);
      break;
    case 0x10b75e19:
      to->mSlaveIdle = CFSMParameterData(in);
      break;
    case 0x78e278d1:
      to->mSlaveSlow = CFSMParameterData(in);
      break;
    case 0xf81eb706:
      to->mSlaveMedium = CFSMParameterData(in);
      break;
    case 0x23da07b1:
      to->mSlaveFast = CFSMParameterData(in);
      break;
    case 0x3c4b6cd1:
      to->mSlaveAscend = CFSMParameterData(in);
      break;
    case 0xe98c92bf:
      to->mSlaveDescend = CFSMParameterData(in);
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
      to->x38d_ = in.ReadBool();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
