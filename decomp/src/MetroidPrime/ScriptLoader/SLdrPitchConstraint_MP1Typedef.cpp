// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPitchConstraint_MP1Typedef.hpp"

SLdrPitchConstraint_MP1Typedef::SLdrPitchConstraint_MP1Typedef()
: mRange(9e+01f)
, mOverride(false) {}

SLdrPitchConstraint_MP1Typedef::~SLdrPitchConstraint_MP1Typedef() {}

void SLdrPitchConstraint_MP1Typedef::Load(SLdrPitchConstraint_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4e335cbf:
      to.mRange = in.ReadReal32();
      break;
    case 0xbd763001:
      to.mOverride = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPitchConstraint_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPitchConstraint_MP1Typedef::DeepCopyTo(const SLdrPitchConstraint_MP1Typedef& from, SLdrPitchConstraint_MP1Typedef& to) {
  to.mRange = from.mRange;
  to.mOverride = from.mOverride;
}

SLdrPitchConstraint_MP1Typedef SLdrPitchConstraint_MP1Typedef::MakeCopy(const SLdrPitchConstraint_MP1Typedef& from) {
  SLdrPitchConstraint_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
