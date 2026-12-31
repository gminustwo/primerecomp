// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorPASTimeScaledForwardLocomotion.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorPASTimeScaledForwardLocomotion::SLdrFSMEditorPASTimeScaledForwardLocomotion()
: SLdrFSMEditorData(0x9c363c0a)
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

SLdrFSMEditorPASTimeScaledForwardLocomotion::~SLdrFSMEditorPASTimeScaledForwardLocomotion() {}

const SLdrFSMEditorPASTimeScaledForwardLocomotion* SLdrFSMEditorPASTimeScaledForwardLocomotion::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorPASTimeScaledForwardLocomotion* >(properties.Find(0x9c363c0a));
}

SLdrFSMEditorPASTimeScaledForwardLocomotion* LoadFSMEditorPASTimeScaledForwardLocomotion(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorPASTimeScaledForwardLocomotion* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorPASTimeScaledForwardLocomotion();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x16ab5554:
      to->mIdle = CFSMParameterData(in);
      break;
    case 0xd25c2a94:
      to->mWalk = CFSMParameterData(in);
      break;
    case 0x4c00ad68:
      to->mJog = CFSMParameterData(in);
      break;
    case 0x90719a6c:
      to->mRun = CFSMParameterData(in);
      break;
    case 0x97c41ddf:
      to->mSprint = CFSMParameterData(in);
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
