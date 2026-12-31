// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGeemerMP1.hpp"

SLdrGeemerMP1::SLdrGeemerMP1()
: mHaltSfx(CObjectId::Invalid())
, mGetUpSfx(CObjectId::Invalid())
, mCrouchSfx(CObjectId::Invalid())
, mAdvanceWpRadius(2.5f)
, x334_(3.6e+02f)
, mAlignAngVel(7.2e+02f)
, x33c_(1.2e+02f)
, mPlayerObstructionMinDist(4e+01f)
, mHaltDelay(3.0f)
, mForwardMoveWeight(0.2f)
, x34c_(0.0f)
, x350_(true)
, x351_(false) {}

SLdrGeemerMP1::~SLdrGeemerMP1() {}

void SLdrGeemerMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrGeemerMP1::Load(SLdrGeemerMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5591251f:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0xb1fe811a:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0x46f9e500:
      to.mHaltSfx = CObjectId(in);
      break;
    case 0x2f735d27:
      to.mGetUpSfx = CObjectId(in);
      break;
    case 0xb38b8c93:
      to.mCrouchSfx = CObjectId(in);
      break;
    case 0xb41419b9:
      to.mAdvanceWpRadius = in.ReadReal32();
      break;
    case 0x93ce8272:
      to.x334_ = in.ReadReal32();
      break;
    case 0x8b48305d:
      to.mAlignAngVel = in.ReadReal32();
      break;
    case 0x85987126:
      to.x33c_ = in.ReadReal32();
      break;
    case 0xeff69f45:
      to.mPlayerObstructionMinDist = in.ReadReal32();
      break;
    case 0x746db37c:
      to.mHaltDelay = in.ReadReal32();
      break;
    case 0xbc5356b2:
      to.mForwardMoveWeight = in.ReadReal32();
      break;
    case 0x852d03d4:
      to.x34c_ = in.ReadReal32();
      break;
    case 0x6528cb3f:
      to.x350_ = in.ReadBool();
      break;
    case 0x057b956c:
      to.x351_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrGeemerMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5591251f:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xb1fe811a:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrGeemerMP1::DeepCopyTo(const SLdrGeemerMP1& from, SLdrGeemerMP1& to) {
  SLdrPatterned_MP1Typedef::DeepCopyTo(from.mPatterned, to.mPatterned);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  to.mHaltSfx = from.mHaltSfx;
  to.mGetUpSfx = from.mGetUpSfx;
  to.mCrouchSfx = from.mCrouchSfx;
  to.mAdvanceWpRadius = from.mAdvanceWpRadius;
  to.x334_ = from.x334_;
  to.mAlignAngVel = from.mAlignAngVel;
  to.x33c_ = from.x33c_;
  to.mPlayerObstructionMinDist = from.mPlayerObstructionMinDist;
  to.mHaltDelay = from.mHaltDelay;
  to.mForwardMoveWeight = from.mForwardMoveWeight;
  to.x34c_ = from.x34c_;
  to.x350_ = from.x350_;
  to.x351_ = from.x351_;
}

SLdrGeemerMP1 SLdrGeemerMP1::MakeCopy(const SLdrGeemerMP1& from) {
  SLdrGeemerMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrGeemerMP1);
