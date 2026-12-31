// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSoundMP1.hpp"

SLdrSoundMP1::SLdrSoundMP1()
: mSoundId(CObjectId::Invalid())
, mMaxDist(5e+01f)
, mDistComp(0.2f)
, mStartDelay(0.0f)
, mMinVol(20)
, mVol(127)
, mPrio(127)
, mPan(64)
, mPitch(0)
, x38_(ELdrBooleanOverride(0))
, x3c_(ELdrBooleanOverride(0))
, mLooped(false)
, mNonEmitter(false)
, mAutoStart(false)
, mOcclusionTest(false)
, mAcoustics(true)
, mWorldSfx(false)
, mAllowDuplicates(false)
, x47_(true) {}

SLdrSoundMP1::~SLdrSoundMP1() {}

void SLdrSoundMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrSoundMP1::Load(SLdrSoundMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8454ba6c:
      to.mSoundId = CObjectId(in);
      break;
    case 0xb760f1dd:
      to.mMaxDist = in.ReadReal32();
      break;
    case 0x84c50b42:
      to.mDistComp = in.ReadReal32();
      break;
    case 0x8a2398b0:
      to.mStartDelay = in.ReadReal32();
      break;
    case 0x32e7bded:
      to.mMinVol = in.ReadInt32();
      break;
    case 0xb3053e42:
      to.mVol = in.ReadInt32();
      break;
    case 0xc8cfe2a2:
      to.mPrio = in.ReadInt32();
      break;
    case 0x8e370de3:
      to.mPan = in.ReadInt32();
      break;
    case 0xd15cf2d1:
      to.mPitch = in.ReadInt32();
      break;
    case 0xf50cca8d:
      to.x38_ = LdrToEnum_BooleanOverride(in);
      break;
    case 0x667305bc:
      to.x3c_ = LdrToEnum_BooleanOverride(in);
      break;
    case 0x666189db:
      to.mLooped = in.ReadBool();
      break;
    case 0x6d117531:
      to.mNonEmitter = in.ReadBool();
      break;
    case 0xd0fac937:
      to.mAutoStart = in.ReadBool();
      break;
    case 0xb7261d4f:
      to.mOcclusionTest = in.ReadBool();
      break;
    case 0x3709bb5f:
      to.mAcoustics = in.ReadBool();
      break;
    case 0x812384e2:
      to.mWorldSfx = in.ReadBool();
      break;
    case 0x71ce4312:
      to.mAllowDuplicates = in.ReadBool();
      break;
    case 0x1c65045d:
      to.x47_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSoundMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrSoundMP1::DeepCopyTo(const SLdrSoundMP1& from, SLdrSoundMP1& to) {
  to.mSoundId = from.mSoundId;
  to.mMaxDist = from.mMaxDist;
  to.mDistComp = from.mDistComp;
  to.mStartDelay = from.mStartDelay;
  to.mMinVol = from.mMinVol;
  to.mVol = from.mVol;
  to.mPrio = from.mPrio;
  to.mPan = from.mPan;
  to.mPitch = from.mPitch;
  to.x38_ = from.x38_;
  to.x3c_ = from.x3c_;
  to.mLooped = from.mLooped;
  to.mNonEmitter = from.mNonEmitter;
  to.mAutoStart = from.mAutoStart;
  to.mOcclusionTest = from.mOcclusionTest;
  to.mAcoustics = from.mAcoustics;
  to.mWorldSfx = from.mWorldSfx;
  to.mAllowDuplicates = from.mAllowDuplicates;
  to.x47_ = from.x47_;
}

SLdrSoundMP1 SLdrSoundMP1::MakeCopy(const SLdrSoundMP1& from) {
  SLdrSoundMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrSoundMP1);
