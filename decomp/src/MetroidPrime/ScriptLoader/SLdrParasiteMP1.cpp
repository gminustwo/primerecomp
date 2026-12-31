// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrParasiteMP1.hpp"

SLdrParasiteMP1::SLdrParasiteMP1()
: mFlavor(0)
, mMaxTelegraphReactDist(1e+01f)
, mAdvanceWpRadius(2.5f)
, x30c_(3.6e+02f)
, mAlignAngVel(1.8e+02f)
, x314_(1.2e+02f)
, mStuckTimeThreshold(0.2f)
, mCollisionCloseMargin(0.4f)
, mParasiteSearchRadius(6.0f)
, mParasiteSeparationDist(2.6f)
, mParasiteSeparationWeight(1.0f)
, mParasiteAlignmentWeight(0.8f)
, mParasiteCohesionWeight(0.7f)
, mDestinationSeekWeight(0.9f)
, mForwardMoveWeight(0.2f)
, mPlayerSeparationDist(1.3f)
, mPlayerSeparationWeight(0.2f)
, mPlayerObstructionMinDist(4e+01f)
, x348_(0.0f)
, mDisableMove(false)
, x34d_(false)
, x34e_(false) {}

SLdrParasiteMP1::~SLdrParasiteMP1() {}

void SLdrParasiteMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrParasiteMP1::Load(SLdrParasiteMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf5ce6651:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0x5eca53be:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0x05939fb9:
      to.mFlavor = in.ReadInt32();
      break;
    case 0x08f639f7:
      to.mMaxTelegraphReactDist = in.ReadReal32();
      break;
    case 0x1948fe36:
      to.mAdvanceWpRadius = in.ReadReal32();
      break;
    case 0x78340526:
      to.x30c_ = in.ReadReal32();
      break;
    case 0x1e73d2a4:
      to.mAlignAngVel = in.ReadReal32();
      break;
    case 0xb2c4dd91:
      to.x314_ = in.ReadReal32();
      break;
    case 0x41f62e5c:
      to.mStuckTimeThreshold = in.ReadReal32();
      break;
    case 0x091e1605:
      to.mCollisionCloseMargin = in.ReadReal32();
      break;
    case 0xe11009fb:
      to.mParasiteSearchRadius = in.ReadReal32();
      break;
    case 0x5dd2592e:
      to.mParasiteSeparationDist = in.ReadReal32();
      break;
    case 0x535ad5da:
      to.mParasiteSeparationWeight = in.ReadReal32();
      break;
    case 0x5a5ea7a9:
      to.mParasiteAlignmentWeight = in.ReadReal32();
      break;
    case 0xdd3470e3:
      to.mParasiteCohesionWeight = in.ReadReal32();
      break;
    case 0xb64a3b2b:
      to.mDestinationSeekWeight = in.ReadReal32();
      break;
    case 0x41446981:
      to.mForwardMoveWeight = in.ReadReal32();
      break;
    case 0x91fa0a3b:
      to.mPlayerSeparationDist = in.ReadReal32();
      break;
    case 0xb158beed:
      to.mPlayerSeparationWeight = in.ReadReal32();
      break;
    case 0x99961838:
      to.mPlayerObstructionMinDist = in.ReadReal32();
      break;
    case 0xef64786b:
      to.x348_ = in.ReadReal32();
      break;
    case 0x06762d86:
      to.mDisableMove = in.ReadBool();
      break;
    case 0x912a912f:
      to.x34d_ = in.ReadBool();
      break;
    case 0xfef1720d:
      to.x34e_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrParasiteMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf5ce6651:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x5eca53be:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrParasiteMP1::DeepCopyTo(const SLdrParasiteMP1& from, SLdrParasiteMP1& to) {
  SLdrPatterned_MP1Typedef::DeepCopyTo(from.mPatterned, to.mPatterned);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  to.mFlavor = from.mFlavor;
  to.mMaxTelegraphReactDist = from.mMaxTelegraphReactDist;
  to.mAdvanceWpRadius = from.mAdvanceWpRadius;
  to.x30c_ = from.x30c_;
  to.mAlignAngVel = from.mAlignAngVel;
  to.x314_ = from.x314_;
  to.mStuckTimeThreshold = from.mStuckTimeThreshold;
  to.mCollisionCloseMargin = from.mCollisionCloseMargin;
  to.mParasiteSearchRadius = from.mParasiteSearchRadius;
  to.mParasiteSeparationDist = from.mParasiteSeparationDist;
  to.mParasiteSeparationWeight = from.mParasiteSeparationWeight;
  to.mParasiteAlignmentWeight = from.mParasiteAlignmentWeight;
  to.mParasiteCohesionWeight = from.mParasiteCohesionWeight;
  to.mDestinationSeekWeight = from.mDestinationSeekWeight;
  to.mForwardMoveWeight = from.mForwardMoveWeight;
  to.mPlayerSeparationDist = from.mPlayerSeparationDist;
  to.mPlayerSeparationWeight = from.mPlayerSeparationWeight;
  to.mPlayerObstructionMinDist = from.mPlayerObstructionMinDist;
  to.x348_ = from.x348_;
  to.mDisableMove = from.mDisableMove;
  to.x34d_ = from.x34d_;
  to.x34e_ = from.x34e_;
}

SLdrParasiteMP1 SLdrParasiteMP1::MakeCopy(const SLdrParasiteMP1& from) {
  SLdrParasiteMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrParasiteMP1);
