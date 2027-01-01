// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorFlyerTimeScaledForwardLocomotion.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorFlyerTimeScaledForwardLocomotion::SLdrFSMEditorFlyerTimeScaledForwardLocomotion()
: SLdrFSMEditorData(0xae6c9fcc)
, mIdle(-1)
, mSlow(-1)
, mMedium(-1)
, mFast(-1)
, mAscend(-1)
, mDescend(-1)
, mMinSpeed(0.0625f)
, mMinSlowRate(0.25f)
, mMaxSlowRate(1.4f)
, mMinMediumRate(0.0f)
, mMaxMediumRate(1.6f)
, mMinFastRate(0.0f)
, mMinStateTime(0.2f)
, mMirroring(1)
, mUseAlternatives(false)
, x45_(false) {}

SLdrFSMEditorFlyerTimeScaledForwardLocomotion::~SLdrFSMEditorFlyerTimeScaledForwardLocomotion() {}

const SLdrFSMEditorFlyerTimeScaledForwardLocomotion* SLdrFSMEditorFlyerTimeScaledForwardLocomotion::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorFlyerTimeScaledForwardLocomotion* >(properties.Find(0xae6c9fcc));
}

SLdrFSMEditorFlyerTimeScaledForwardLocomotion* LoadFSMEditorFlyerTimeScaledForwardLocomotion(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorFlyerTimeScaledForwardLocomotion* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorFlyerTimeScaledForwardLocomotion();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x16ab5554:
      to->mIdle = in.ReadInt32();
      break;
    case 0xd25c2a94:
      to->mSlow = in.ReadInt32();
      break;
    case 0x4c00ad68:
      to->mMedium = in.ReadInt32();
      break;
    case 0x97c41ddf:
      to->mFast = in.ReadInt32();
      break;
    case 0x29ef352d:
      to->mAscend = in.ReadInt32();
      break;
    case 0x4332c0fa:
      to->mDescend = in.ReadInt32();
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
      to->x45_ = in.ReadBool();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
