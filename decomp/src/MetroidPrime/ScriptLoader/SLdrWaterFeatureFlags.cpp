// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrWaterFeatureFlags.hpp"

SLdrWaterFeatureFlags::SLdrWaterFeatureFlags()
: x0_(true)
, x1_(true)
, x2_(true)
, x3_(true)
, x4_(true)
, x5_(false)
, x6_(true)
, x7_(false)
, x8_(true)
, x9_(false)
, xa_(false) {}

SLdrWaterFeatureFlags::~SLdrWaterFeatureFlags() {}

void SLdrWaterFeatureFlags::Load(SLdrWaterFeatureFlags& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8b294d2e:
      to.x0_ = in.ReadBool();
      break;
    case 0x68999d0e:
      to.x1_ = in.ReadBool();
      break;
    case 0xd7f0419b:
      to.x2_ = in.ReadBool();
      break;
    case 0xbf2c11db:
      to.x3_ = in.ReadBool();
      break;
    case 0xf2d5d4be:
      to.x4_ = in.ReadBool();
      break;
    case 0xfcfce6e6:
      to.x5_ = in.ReadBool();
      break;
    case 0x54ad680d:
      to.x6_ = in.ReadBool();
      break;
    case 0x1878894a:
      to.x7_ = in.ReadBool();
      break;
    case 0xf0965f0d:
      to.x8_ = in.ReadBool();
      break;
    case 0x8c79533e:
      to.x9_ = in.ReadBool();
      break;
    case 0x802d7816:
      to.xa_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrWaterFeatureFlags::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrWaterFeatureFlags::DeepCopyTo(const SLdrWaterFeatureFlags& from, SLdrWaterFeatureFlags& to) {
  to.x0_ = from.x0_;
  to.x1_ = from.x1_;
  to.x2_ = from.x2_;
  to.x3_ = from.x3_;
  to.x4_ = from.x4_;
  to.x5_ = from.x5_;
  to.x6_ = from.x6_;
  to.x7_ = from.x7_;
  to.x8_ = from.x8_;
  to.x9_ = from.x9_;
  to.xa_ = from.xa_;
}

SLdrWaterFeatureFlags SLdrWaterFeatureFlags::MakeCopy(const SLdrWaterFeatureFlags& from) {
  SLdrWaterFeatureFlags copy;
  DeepCopyTo(from, copy);
  return copy;
}
