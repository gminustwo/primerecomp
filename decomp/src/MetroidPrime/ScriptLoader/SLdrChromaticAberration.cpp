// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrChromaticAberration.hpp"

SLdrChromaticAberration::SLdrChromaticAberration()
: x48_(3.0f)
, x4c_(0.0f)
, x50_(0.1f)
, x54_(0.25f)
, x58_(1.0f)
, x5c_(1.0f)
, x60_(false)
, x61_(false)
, x62_(false) {}

SLdrChromaticAberration::~SLdrChromaticAberration() {}

void SLdrChromaticAberration::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrChromaticAberration::Load(SLdrChromaticAberration& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb14d5ea2:
      SLdrGameHintData::Load(to.mGameHintData, in, context);
      break;
    case 0xbb79fdd8:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x20ac31e1:
      to.x48_ = in.ReadReal32();
      break;
    case 0x26d2d5e4:
      to.x4c_ = in.ReadReal32();
      break;
    case 0xce1465c5:
      to.x50_ = in.ReadReal32();
      break;
    case 0xfb3bd552:
      to.x54_ = in.ReadReal32();
      break;
    case 0x5b91a51b:
      to.x58_ = in.ReadReal32();
      break;
    case 0xa1a1889d:
      to.x5c_ = in.ReadReal32();
      break;
    case 0xbb22a262:
      to.x60_ = in.ReadBool();
      break;
    case 0x04ad2672:
      to.x61_ = in.ReadBool();
      break;
    case 0x83fa4203:
      to.x62_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrChromaticAberration::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb14d5ea2:
      size += SLdrGameHintData::CalculateAllocatedMemorySize(in);
      break;
    case 0xbb79fdd8:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrChromaticAberration::DeepCopyTo(const SLdrChromaticAberration& from, SLdrChromaticAberration& to) {
  SLdrGameHintData::DeepCopyTo(from.mGameHintData, to.mGameHintData);
  to.mSpline = from.mSpline;
  to.x48_ = from.x48_;
  to.x4c_ = from.x4c_;
  to.x50_ = from.x50_;
  to.x54_ = from.x54_;
  to.x58_ = from.x58_;
  to.x5c_ = from.x5c_;
  to.x60_ = from.x60_;
  to.x61_ = from.x61_;
  to.x62_ = from.x62_;
}

SLdrChromaticAberration SLdrChromaticAberration::MakeCopy(const SLdrChromaticAberration& from) {
  SLdrChromaticAberration copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrChromaticAberration);
