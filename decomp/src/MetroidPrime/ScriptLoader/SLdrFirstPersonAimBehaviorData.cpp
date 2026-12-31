// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFirstPersonAimBehaviorData.hpp"

SLdrFirstPersonAimBehaviorData::SLdrFirstPersonAimBehaviorData()
: mYawSpeed(6e+01f)
, mPitchSpeed(33.75f)
, mMaxBoostAngle(1.2e+02f)
, mMinPitch(-5e+01f)
, mMaxPitch(5e+01f)
, mInitialPitch(0.0f)
, mUseBoost(true)
, mResetPitch(false)
, x1aa_(false)
, x1ab_(false)
, x1ac_(false)
, x1ad_(false)
, mIgnoreHeldPitch(true) {}

SLdrFirstPersonAimBehaviorData::~SLdrFirstPersonAimBehaviorData() {}

ETypedefInterfaceType SLdrFirstPersonAimBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x0de3a27b); }

void SLdrFirstPersonAimBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrFirstPersonAimBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrFirstPersonAimBehaviorData > copy = rstl::make_ncrc_ptr< SLdrFirstPersonAimBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrFirstPersonAimBehaviorData::Load(SLdrFirstPersonAimBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5c0f729b:
      to.mStickSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x52746dbe:
      to.mYawBoostSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0xd4d08ba3:
      to.mPitchBoostSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x6eb6a1e7:
      to.xb0_.AssignFromStream(in, context.GetArena());
      break;
    case 0xda579ca1:
      to.xe8_.AssignFromStream(in, context.GetArena());
      break;
    case 0x35f80ed6:
      to.x120_.AssignFromStream(in, context.GetArena());
      break;
    case 0xff28436a:
      to.x158_.AssignFromStream(in, context.GetArena());
      break;
    case 0xeb50cd7d:
      to.mYawSpeed = in.ReadReal32();
      break;
    case 0xbfa59644:
      to.mPitchSpeed = in.ReadReal32();
      break;
    case 0x607e71ba:
      to.mMaxBoostAngle = in.ReadReal32();
      break;
    case 0x34482130:
      to.mMinPitch = in.ReadReal32();
      break;
    case 0x4d741e5c:
      to.mMaxPitch = in.ReadReal32();
      break;
    case 0x19f418ea:
      to.mInitialPitch = in.ReadReal32();
      break;
    case 0xd366d3f3:
      to.mUseBoost = in.ReadBool();
      break;
    case 0x494f1c1a:
      to.mResetPitch = in.ReadBool();
      break;
    case 0xdf6dc671:
      to.x1aa_ = in.ReadBool();
      break;
    case 0x0d4c70b4:
      to.x1ab_ = in.ReadBool();
      break;
    case 0xaf1404ed:
      to.x1ac_ = in.ReadBool();
      break;
    case 0xe63493ec:
      to.x1ad_ = in.ReadBool();
      break;
    case 0xa9280fed:
      to.mIgnoreHeldPitch = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFirstPersonAimBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5c0f729b:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x52746dbe:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xd4d08ba3:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x6eb6a1e7:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xda579ca1:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x35f80ed6:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xff28436a:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrFirstPersonAimBehaviorData::DeepCopyTo(const SLdrFirstPersonAimBehaviorData& from, SLdrFirstPersonAimBehaviorData& to) {
  to.mStickSpline = from.mStickSpline;
  to.mYawBoostSpline = from.mYawBoostSpline;
  to.mPitchBoostSpline = from.mPitchBoostSpline;
  to.xb0_ = from.xb0_;
  to.xe8_ = from.xe8_;
  to.x120_ = from.x120_;
  to.x158_ = from.x158_;
  to.mYawSpeed = from.mYawSpeed;
  to.mPitchSpeed = from.mPitchSpeed;
  to.mMaxBoostAngle = from.mMaxBoostAngle;
  to.mMinPitch = from.mMinPitch;
  to.mMaxPitch = from.mMaxPitch;
  to.mInitialPitch = from.mInitialPitch;
  to.mUseBoost = from.mUseBoost;
  to.mResetPitch = from.mResetPitch;
  to.x1aa_ = from.x1aa_;
  to.x1ab_ = from.x1ab_;
  to.x1ac_ = from.x1ac_;
  to.x1ad_ = from.x1ad_;
  to.mIgnoreHeldPitch = from.mIgnoreHeldPitch;
}

SLdrFirstPersonAimBehaviorData SLdrFirstPersonAimBehaviorData::MakeCopy(const SLdrFirstPersonAimBehaviorData& from) {
  SLdrFirstPersonAimBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrFirstPersonAimBehaviorData);
