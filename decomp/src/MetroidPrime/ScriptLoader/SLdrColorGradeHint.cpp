// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrColorGradeHint.hpp"

SLdrColorGradeHint::SLdrColorGradeHint()
: xc_(2.0f)
, x10_(2.0f)
, x14_(false) {}

SLdrColorGradeHint::~SLdrColorGradeHint() {}

void SLdrColorGradeHint::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrColorGradeHint::Load(SLdrColorGradeHint& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb3d40a89:
      SLdrGameHintData::Load(to.mGameHintData, in, context);
      break;
    case 0x5c6f53d8:
      to.xc_ = in.ReadReal32();
      break;
    case 0xa4967532:
      to.x10_ = in.ReadReal32();
      break;
    case 0x6182fd5e:
      to.x14_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrColorGradeHint::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb3d40a89:
      size += SLdrGameHintData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrColorGradeHint::DeepCopyTo(const SLdrColorGradeHint& from, SLdrColorGradeHint& to) {
  SLdrGameHintData::DeepCopyTo(from.mGameHintData, to.mGameHintData);
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
}

SLdrColorGradeHint SLdrColorGradeHint::MakeCopy(const SLdrColorGradeHint& from) {
  SLdrColorGradeHint copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrColorGradeHint);
