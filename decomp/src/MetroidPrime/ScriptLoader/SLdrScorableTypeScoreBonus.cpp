// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScorableTypeScoreBonus.hpp"

SLdrScorableTypeScoreBonus::SLdrScorableTypeScoreBonus()
: x0_(CDataEnumValue::Invalid())
, x4_(1.0f) {}

SLdrScorableTypeScoreBonus::~SLdrScorableTypeScoreBonus() {}

void SLdrScorableTypeScoreBonus::Load(SLdrScorableTypeScoreBonus& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x38cd650c:
      to.x0_ = CDataEnumValue(in);
      break;
    case 0x77177a96:
      to.x4_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrScorableTypeScoreBonus::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrScorableTypeScoreBonus::DeepCopyTo(const SLdrScorableTypeScoreBonus& from, SLdrScorableTypeScoreBonus& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
}

SLdrScorableTypeScoreBonus SLdrScorableTypeScoreBonus::MakeCopy(const SLdrScorableTypeScoreBonus& from) {
  SLdrScorableTypeScoreBonus copy;
  DeepCopyTo(from, copy);
  return copy;
}
