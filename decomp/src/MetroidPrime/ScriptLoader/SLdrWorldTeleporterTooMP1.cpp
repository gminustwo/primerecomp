// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrWorldTeleporterTooMP1.hpp"

SLdrWorldTeleporterTooMP1::SLdrWorldTeleporterTooMP1()
: mWorldId(CObjectId::Invalid())
, mAreaId(CObjectId::Invalid())
, mPlatformModel(CObjectId::Invalid())
, mBackgroundModel(CObjectId::Invalid())
, mSoundId(CObjectId::Invalid())
, mFontId(CObjectId::Invalid())
, mStringId(CObjectId::Invalid())
, xe0_(rstl::string_l(""))
, mVolume(127)
, mPanning(64)
, mCharFadeIn(0.01f)
, mCharsPerSecond(8.0f)
, mShowDelay(0.0f)
, x10c_(0.0f)
, x110_(2.0f)
, x114_(3.0f)
, mUpElevator(true)
, x119_(false)
, mFadeWhite(false)
, x11b_(false) {}

SLdrWorldTeleporterTooMP1::~SLdrWorldTeleporterTooMP1() {}

void SLdrWorldTeleporterTooMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrWorldTeleporterTooMP1::Load(SLdrWorldTeleporterTooMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd49a517f:
      to.mWorldId = CObjectId(in);
      break;
    case 0x9a5ffb6c:
      to.mAreaId = CObjectId(in);
      break;
    case 0x6aeaee72:
      SLdrAnimSet_MP1Typedef::Load(to.mAnimSet, in, context);
      break;
    case 0xc2536679:
      SLdrVector_MP1Typedef::Load(to.mPlayerScale, in, context);
      break;
    case 0xa7b31f8e:
      to.mPlatformModel = CObjectId(in);
      break;
    case 0x4fb5e821:
      SLdrVector_MP1Typedef::Load(to.mPlatformScale, in, context);
      break;
    case 0x3307e13b:
      to.mBackgroundModel = CObjectId(in);
      break;
    case 0xbb3ae62a:
      SLdrVector_MP1Typedef::Load(to.mBackgroundScale, in, context);
      break;
    case 0x5407bb23:
      to.mSoundId = CObjectId(in);
      break;
    case 0xf0522d6d:
      to.mFontId = CObjectId(in);
      break;
    case 0x980b33e8:
      to.mStringId = CObjectId(in);
      break;
    case 0xb8d54e2c:
      to.xe0_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x82955270:
      to.mVolume = in.ReadInt32();
      break;
    case 0x838c35ff:
      to.mPanning = in.ReadInt32();
      break;
    case 0x5558f09d:
      to.mCharFadeIn = in.ReadReal32();
      break;
    case 0xeefc68e9:
      to.mCharsPerSecond = in.ReadReal32();
      break;
    case 0xa936d90d:
      to.mShowDelay = in.ReadReal32();
      break;
    case 0x53b5754b:
      to.x10c_ = in.ReadReal32();
      break;
    case 0x977347d4:
      to.x110_ = in.ReadReal32();
      break;
    case 0xdc35e803:
      to.x114_ = in.ReadReal32();
      break;
    case 0xa6931c09:
      to.mUpElevator = in.ReadBool();
      break;
    case 0x03fa3ea7:
      to.x119_ = in.ReadBool();
      break;
    case 0x952e3bad:
      to.mFadeWhite = in.ReadBool();
      break;
    case 0x1b68a003:
      to.x11b_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrWorldTeleporterTooMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6aeaee72:
      size += SLdrAnimSet_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xc2536679:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x4fb5e821:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xbb3ae62a:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrWorldTeleporterTooMP1::DeepCopyTo(const SLdrWorldTeleporterTooMP1& from, SLdrWorldTeleporterTooMP1& to) {
  to.mWorldId = from.mWorldId;
  to.mAreaId = from.mAreaId;
  SLdrAnimSet_MP1Typedef::DeepCopyTo(from.mAnimSet, to.mAnimSet);
  SLdrVector_MP1Typedef::DeepCopyTo(from.mPlayerScale, to.mPlayerScale);
  to.mPlatformModel = from.mPlatformModel;
  SLdrVector_MP1Typedef::DeepCopyTo(from.mPlatformScale, to.mPlatformScale);
  to.mBackgroundModel = from.mBackgroundModel;
  SLdrVector_MP1Typedef::DeepCopyTo(from.mBackgroundScale, to.mBackgroundScale);
  to.mSoundId = from.mSoundId;
  to.mFontId = from.mFontId;
  to.mStringId = from.mStringId;
  NScriptLoader::DeepCopy(from.xe0_, to.xe0_);
  to.mVolume = from.mVolume;
  to.mPanning = from.mPanning;
  to.mCharFadeIn = from.mCharFadeIn;
  to.mCharsPerSecond = from.mCharsPerSecond;
  to.mShowDelay = from.mShowDelay;
  to.x10c_ = from.x10c_;
  to.x110_ = from.x110_;
  to.x114_ = from.x114_;
  to.mUpElevator = from.mUpElevator;
  to.x119_ = from.x119_;
  to.mFadeWhite = from.mFadeWhite;
  to.x11b_ = from.x11b_;
}

SLdrWorldTeleporterTooMP1 SLdrWorldTeleporterTooMP1::MakeCopy(const SLdrWorldTeleporterTooMP1& from) {
  SLdrWorldTeleporterTooMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrWorldTeleporterTooMP1);
