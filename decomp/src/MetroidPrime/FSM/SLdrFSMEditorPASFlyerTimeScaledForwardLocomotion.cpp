// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorPASFlyerTimeScaledForwardLocomotion.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorPASFlyerTimeScaledForwardLocomotion::SLdrFSMEditorPASFlyerTimeScaledForwardLocomotion()
: SLdrFSMEditorData(0xf4b44927)
, mMinSpeed(0.0625f)
, mMinSlowRate(0.25f)
, mMaxSlowRate(1.4f)
, mMinMediumRate(0.0f)
, mMaxMediumRate(1.6f)
, mMinFastRate(0.0f)
, mMinStateTime(0.2f)
, mMirroring(1)
, mUseAlternatives(false)
, x1dd_(false) {}

SLdrFSMEditorPASFlyerTimeScaledForwardLocomotion::~SLdrFSMEditorPASFlyerTimeScaledForwardLocomotion() {}

const SLdrFSMEditorPASFlyerTimeScaledForwardLocomotion* SLdrFSMEditorPASFlyerTimeScaledForwardLocomotion::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorPASFlyerTimeScaledForwardLocomotion* >(properties.Find(0xf4b44927));
}

SLdrFSMEditorPASFlyerTimeScaledForwardLocomotion* LoadFSMEditorPASFlyerTimeScaledForwardLocomotion(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorPASFlyerTimeScaledForwardLocomotion* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorPASFlyerTimeScaledForwardLocomotion();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x16ab5554:
      to->mIdle = CFSMParameterData(in);
      break;
    case 0xd25c2a94:
      to->mSlow = CFSMParameterData(in);
      break;
    case 0x4c00ad68:
      to->mMedium = CFSMParameterData(in);
      break;
    case 0x97c41ddf:
      to->mFast = CFSMParameterData(in);
      break;
    case 0x29ef352d:
      to->mAscend = CFSMParameterData(in);
      break;
    case 0x4332c0fa:
      to->mDescend = CFSMParameterData(in);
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
      to->x1dd_ = in.ReadBool();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
