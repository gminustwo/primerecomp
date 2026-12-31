// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSimpleMotionBehaviorData.hpp"

SLdrSimpleMotionBehaviorData::SLdrSimpleMotionBehaviorData()
: mVerticalFactorSpeed(3e+01f)
, mMinVerticalFactor(1.0f)
, mMaxVerticalFactor(15.0f)
, mFallingVerticalFactor(0.0f)
, mSeparateVertical(false) {}

SLdrSimpleMotionBehaviorData::~SLdrSimpleMotionBehaviorData() {}

ETypedefInterfaceType SLdrSimpleMotionBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xbb84c366); }

void SLdrSimpleMotionBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrSimpleMotionBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrSimpleMotionBehaviorData > copy = rstl::make_ncrc_ptr< SLdrSimpleMotionBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrSimpleMotionBehaviorData::Load(SLdrSimpleMotionBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa3625dbd:
      SLdrConvergence::Load(to.mMotionConvergence, in, context);
      break;
    case 0xae2b6bd0:
      SLdrConvergence::Load(to.mVerticalConvergence, in, context);
      break;
    case 0xab048300:
      SLdrConvergence::Load(to.mVerticalFactorConvergence, in, context);
      break;
    case 0x8c8f86df:
      to.mVerticalFactorSpeed = in.ReadReal32();
      break;
    case 0x0afd411d:
      to.mMinVerticalFactor = in.ReadReal32();
      break;
    case 0x91b10398:
      to.mMaxVerticalFactor = in.ReadReal32();
      break;
    case 0xe7e7556b:
      to.mFallingVerticalFactor = in.ReadReal32();
      break;
    case 0xd5d1527b:
      to.mSeparateVertical = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSimpleMotionBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa3625dbd:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    case 0xae2b6bd0:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    case 0xab048300:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrSimpleMotionBehaviorData::DeepCopyTo(const SLdrSimpleMotionBehaviorData& from, SLdrSimpleMotionBehaviorData& to) {
  SLdrConvergence::DeepCopyTo(from.mMotionConvergence, to.mMotionConvergence);
  SLdrConvergence::DeepCopyTo(from.mVerticalConvergence, to.mVerticalConvergence);
  SLdrConvergence::DeepCopyTo(from.mVerticalFactorConvergence, to.mVerticalFactorConvergence);
  to.mVerticalFactorSpeed = from.mVerticalFactorSpeed;
  to.mMinVerticalFactor = from.mMinVerticalFactor;
  to.mMaxVerticalFactor = from.mMaxVerticalFactor;
  to.mFallingVerticalFactor = from.mFallingVerticalFactor;
  to.mSeparateVertical = from.mSeparateVertical;
}

SLdrSimpleMotionBehaviorData SLdrSimpleMotionBehaviorData::MakeCopy(const SLdrSimpleMotionBehaviorData& from) {
  SLdrSimpleMotionBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrSimpleMotionBehaviorData);
