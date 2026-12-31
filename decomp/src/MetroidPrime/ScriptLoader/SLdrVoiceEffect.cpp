// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrVoiceEffect.hpp"

SLdrVoiceEffect::SLdrVoiceEffect()
: xb0_(0.5f)
, mBoundsSplineType(ELdrBoundsSplineType(0))
, mVoiceSpatialParameter(ELdrVoiceSpatialParameter(0))
, xbc_(false)
, xbd_(false)
, xbe_(false)
, xbf_(false) {}

SLdrVoiceEffect::~SLdrVoiceEffect() {}

void SLdrVoiceEffect::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrVoiceEffect::Load(SLdrVoiceEffect& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0bc37c6f:
      SLdrAcousticBounds::Load(to.mAcousticBounds, in, context);
      break;
    case 0xee6cc99d:
      NScriptLoader::LoadStructures(to.x18_, in, context);
      break;
    case 0x640e46c8:
      to.x40_.AssignFromStream(in, context.GetArena());
      break;
    case 0xe3c163e0:
      to.x78_.AssignFromStream(in, context.GetArena());
      break;
    case 0xbb5c2bc0:
      to.xb0_ = in.ReadReal32();
      break;
    case 0x86f6cf69:
      to.mBoundsSplineType = LdrToEnum_BoundsSplineType(in);
      break;
    case 0xf5032ed3:
      to.mVoiceSpatialParameter = LdrToEnum_VoiceSpatialParameter(in);
      break;
    case 0x508300a7:
      to.xbc_ = in.ReadBool();
      break;
    case 0xe9e8953d:
      to.xbd_ = in.ReadBool();
      break;
    case 0x05d247a6:
      to.xbe_ = in.ReadBool();
      break;
    case 0x8923e96c:
      to.xbf_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrVoiceEffect::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0bc37c6f:
      size += SLdrAcousticBounds::CalculateAllocatedMemorySize(in);
      break;
    case 0xee6cc99d:
      NScriptLoader::AddListSize< SLdrAudioEffectSettings >(size, in);
      break;
    case 0x640e46c8:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xe3c163e0:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrVoiceEffect::DeepCopyTo(const SLdrVoiceEffect& from, SLdrVoiceEffect& to) {
  SLdrAcousticBounds::DeepCopyTo(from.mAcousticBounds, to.mAcousticBounds);
  NScriptLoader::DeepCopy(from.x18_, to.x18_);
  to.x40_ = from.x40_;
  to.x78_ = from.x78_;
  to.xb0_ = from.xb0_;
  to.mBoundsSplineType = from.mBoundsSplineType;
  to.mVoiceSpatialParameter = from.mVoiceSpatialParameter;
  to.xbc_ = from.xbc_;
  to.xbd_ = from.xbd_;
  to.xbe_ = from.xbe_;
  to.xbf_ = from.xbf_;
}

SLdrVoiceEffect SLdrVoiceEffect::MakeCopy(const SLdrVoiceEffect& from) {
  SLdrVoiceEffect copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrVoiceEffect);
