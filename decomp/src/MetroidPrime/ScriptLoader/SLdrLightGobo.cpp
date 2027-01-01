// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLightGobo.hpp"

SLdrLightGobo::SLdrLightGobo()
: x0_(CObjectId::Invalid())
, x70_(false) {}

SLdrLightGobo::~SLdrLightGobo() {}

void SLdrLightGobo::Load(SLdrLightGobo& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3178da0a:
      to.x0_ = CObjectId(in);
      break;
    case 0xb365c979:
      SLdrLightGoboAnim::Load(to.mLightGoboAnim, in, context);
      break;
    case 0x93f16884:
      SLdrLightGoboRadialAnim::Load(to.mLightGoboRadialAnim, in, context);
      break;
    case 0xbf7d877d:
      to.x70_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLightGobo::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb365c979:
      size += SLdrLightGoboAnim::CalculateAllocatedMemorySize(in);
      break;
    case 0x93f16884:
      size += SLdrLightGoboRadialAnim::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrLightGobo::DeepCopyTo(const SLdrLightGobo& from, SLdrLightGobo& to) {
  to.x0_ = from.x0_;
  SLdrLightGoboAnim::DeepCopyTo(from.mLightGoboAnim, to.mLightGoboAnim);
  SLdrLightGoboRadialAnim::DeepCopyTo(from.mLightGoboRadialAnim, to.mLightGoboRadialAnim);
  to.x70_ = from.x70_;
}

SLdrLightGobo SLdrLightGobo::MakeCopy(const SLdrLightGobo& from) {
  SLdrLightGobo copy;
  DeepCopyTo(from, copy);
  return copy;
}
