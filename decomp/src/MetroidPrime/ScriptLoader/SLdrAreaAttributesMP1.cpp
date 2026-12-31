// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAreaAttributesMP1.hpp"

SLdrAreaAttributesMP1::SLdrAreaAttributesMP1()
: mSkybox(CObjectId::Invalid())
, mFxType(0)
, mEnvFxDensity(1.0f)
, mEnvFxOpacity(1.0f)
, x24_(1)
, mThermalHeat(0.0f)
, mXrayFogDistance(1.0f)
, mWorldLightingLevel(1.0f)
, mPhazonType(0)
, mShowSkybox(false) {}

SLdrAreaAttributesMP1::~SLdrAreaAttributesMP1() {}

void SLdrAreaAttributesMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAreaAttributesMP1::Load(SLdrAreaAttributesMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x85d4a657:
      to.mSkybox = CObjectId(in);
      break;
    case 0x5996e5a6:
      to.mFxType = in.ReadInt32();
      break;
    case 0xfd2c3b59:
      to.mEnvFxDensity = in.ReadReal32();
      break;
    case 0xfeac06d0:
      to.mEnvFxOpacity = in.ReadReal32();
      break;
    case 0x86bd23b4:
      to.x24_ = in.ReadInt32();
      break;
    case 0x4a503730:
      to.mThermalHeat = in.ReadReal32();
      break;
    case 0xf66e735d:
      to.mXrayFogDistance = in.ReadReal32();
      break;
    case 0xde03b5b3:
      to.mWorldLightingLevel = in.ReadReal32();
      break;
    case 0xbe855b91:
      to.mPhazonType = in.ReadInt32();
      break;
    case 0x4c8fe8d6:
      to.mShowSkybox = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAreaAttributesMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAreaAttributesMP1::DeepCopyTo(const SLdrAreaAttributesMP1& from, SLdrAreaAttributesMP1& to) {
  to.mSkybox = from.mSkybox;
  to.mFxType = from.mFxType;
  to.mEnvFxDensity = from.mEnvFxDensity;
  to.mEnvFxOpacity = from.mEnvFxOpacity;
  to.x24_ = from.x24_;
  to.mThermalHeat = from.mThermalHeat;
  to.mXrayFogDistance = from.mXrayFogDistance;
  to.mWorldLightingLevel = from.mWorldLightingLevel;
  to.mPhazonType = from.mPhazonType;
  to.mShowSkybox = from.mShowSkybox;
}

SLdrAreaAttributesMP1 SLdrAreaAttributesMP1::MakeCopy(const SLdrAreaAttributesMP1& from) {
  SLdrAreaAttributesMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAreaAttributesMP1);
