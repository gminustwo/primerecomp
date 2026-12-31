// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrChainLightning.hpp"

SLdrChainLightning::SLdrChainLightning()
: xf0_(13.0f)
, xf4_(3)
, xf8_(0.5f) {}

SLdrChainLightning::~SLdrChainLightning() {}

void SLdrChainLightning::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrChainLightning::Load(SLdrChainLightning& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6a1ba15e:
      SLdrDamageInfo::Load(to.mDamageInfo, in, context);
      break;
    case 0x4af332f5:
      SLdrMinMaxDouble::Load(to.mMinMaxDouble, in, context);
      break;
    case 0x0848107e:
      to.xf0_ = in.ReadReal32();
      break;
    case 0x9588437c:
      to.xf4_ = in.ReadInt32();
      break;
    case 0x810daef9:
      to.xf8_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrChainLightning::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6a1ba15e:
      size += SLdrDamageInfo::CalculateAllocatedMemorySize(in);
      break;
    case 0x4af332f5:
      size += SLdrMinMaxDouble::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrChainLightning::DeepCopyTo(const SLdrChainLightning& from, SLdrChainLightning& to) {
  SLdrDamageInfo::DeepCopyTo(from.mDamageInfo, to.mDamageInfo);
  SLdrMinMaxDouble::DeepCopyTo(from.mMinMaxDouble, to.mMinMaxDouble);
  to.xf0_ = from.xf0_;
  to.xf4_ = from.xf4_;
  to.xf8_ = from.xf8_;
}

SLdrChainLightning SLdrChainLightning::MakeCopy(const SLdrChainLightning& from) {
  SLdrChainLightning copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrChainLightning);
