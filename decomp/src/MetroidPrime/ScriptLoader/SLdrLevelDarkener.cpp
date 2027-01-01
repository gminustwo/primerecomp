// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLevelDarkener.hpp"

SLdrLevelDarkener::SLdrLevelDarkener()
: x8_(CColor4f(0.0f, 0.0f, 0.0f, 1.0f))
, x18_(0.5f)
, x1c_(false) {}

SLdrLevelDarkener::~SLdrLevelDarkener() {}

void SLdrLevelDarkener::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrLevelDarkener::Load(SLdrLevelDarkener& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9942de35:
      to.x8_ = CColor4f(in);
      break;
    case 0x5b667b13:
      to.x18_ = in.ReadReal32();
      break;
    case 0x65c4eda5:
      to.x1c_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLevelDarkener::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrLevelDarkener::DeepCopyTo(const SLdrLevelDarkener& from, SLdrLevelDarkener& to) {
  to.x8_ = from.x8_;
  to.x18_ = from.x18_;
  to.x1c_ = from.x1c_;
}

SLdrLevelDarkener SLdrLevelDarkener::MakeCopy(const SLdrLevelDarkener& from) {
  SLdrLevelDarkener copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrLevelDarkener);
