// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDoorMP1.hpp"

SLdrDoorMP1::SLdrDoorMP1()
: mAnimationLength(3.0f)
, mOpen(true)
, mProjectilesCollide(false)
, mBallDoor(false)
, x173_(true)
, x174_(true)
, x175_(false) {}

SLdrDoorMP1::~SLdrDoorMP1() {}

void SLdrDoorMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrDoorMP1::Load(SLdrDoorMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x275a54bd:
      SLdrAnimSet_MP1Typedef::Load(to.mAnimSet, in, context);
      break;
    case 0xc0fce2da:
      SLdrVector_MP1Typedef::Load(to.mOrbitPos, in, context);
      break;
    case 0xd174ca3a:
      SLdrVector_MP1Typedef::Load(to.mCollisionExtent, in, context);
      break;
    case 0x8d02165a:
      SLdrVector_MP1Typedef::Load(to.mCollisionOffset, in, context);
      break;
    case 0x6bd9279d:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0x6b1526e4:
      SLdrMapInfo_MP1Typedef::Load(to.mMapInfo, in, context);
      break;
    case 0x76a9774c:
      to.mAnimationLength = in.ReadReal32();
      break;
    case 0x543c963c:
      to.mOpen = in.ReadBool();
      break;
    case 0x29a96e43:
      to.mProjectilesCollide = in.ReadBool();
      break;
    case 0x2904105c:
      to.mBallDoor = in.ReadBool();
      break;
    case 0x97d8e95c:
      to.x173_ = in.ReadBool();
      break;
    case 0x0ad017db:
      to.x174_ = in.ReadBool();
      break;
    case 0xcd82c890:
      to.x175_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDoorMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x275a54bd:
      size += SLdrAnimSet_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xc0fce2da:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xd174ca3a:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x8d02165a:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x6bd9279d:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x6b1526e4:
      size += SLdrMapInfo_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrDoorMP1::DeepCopyTo(const SLdrDoorMP1& from, SLdrDoorMP1& to) {
  SLdrAnimSet_MP1Typedef::DeepCopyTo(from.mAnimSet, to.mAnimSet);
  SLdrVector_MP1Typedef::DeepCopyTo(from.mOrbitPos, to.mOrbitPos);
  SLdrVector_MP1Typedef::DeepCopyTo(from.mCollisionExtent, to.mCollisionExtent);
  SLdrVector_MP1Typedef::DeepCopyTo(from.mCollisionOffset, to.mCollisionOffset);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  SLdrMapInfo_MP1Typedef::DeepCopyTo(from.mMapInfo, to.mMapInfo);
  to.mAnimationLength = from.mAnimationLength;
  to.mOpen = from.mOpen;
  to.mProjectilesCollide = from.mProjectilesCollide;
  to.mBallDoor = from.mBallDoor;
  to.x173_ = from.x173_;
  to.x174_ = from.x174_;
  to.x175_ = from.x175_;
}

SLdrDoorMP1 SLdrDoorMP1::MakeCopy(const SLdrDoorMP1& from) {
  SLdrDoorMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrDoorMP1);
