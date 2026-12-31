// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrZOffset_MP1Typedef.hpp"

SLdrZOffset_MP1Typedef::SLdrZOffset_MP1Typedef()
: mElevation(2.7f)
, mOverride(false) {}

SLdrZOffset_MP1Typedef::~SLdrZOffset_MP1Typedef() {}

void SLdrZOffset_MP1Typedef::Load(SLdrZOffset_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x82bd68f4:
      to.mElevation = in.ReadReal32();
      break;
    case 0xcd2cec57:
      to.mOverride = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrZOffset_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrZOffset_MP1Typedef::DeepCopyTo(const SLdrZOffset_MP1Typedef& from, SLdrZOffset_MP1Typedef& to) {
  to.mElevation = from.mElevation;
  to.mOverride = from.mOverride;
}

SLdrZOffset_MP1Typedef SLdrZOffset_MP1Typedef::MakeCopy(const SLdrZOffset_MP1Typedef& from) {
  SLdrZOffset_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
