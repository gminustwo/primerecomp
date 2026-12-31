// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLookAtOffset_MP1Typedef.hpp"

SLdrLookAtOffset_MP1Typedef::SLdrLookAtOffset_MP1Typedef()
: mOverride(false) {}

SLdrLookAtOffset_MP1Typedef::~SLdrLookAtOffset_MP1Typedef() {}

void SLdrLookAtOffset_MP1Typedef::Load(SLdrLookAtOffset_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb92bf314:
      SLdrVector_MP1Typedef::Load(to.mOffset, in, context);
      break;
    case 0xf10e4db1:
      to.mOverride = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLookAtOffset_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb92bf314:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrLookAtOffset_MP1Typedef::DeepCopyTo(const SLdrLookAtOffset_MP1Typedef& from, SLdrLookAtOffset_MP1Typedef& to) {
  SLdrVector_MP1Typedef::DeepCopyTo(from.mOffset, to.mOffset);
  to.mOverride = from.mOverride;
}

SLdrLookAtOffset_MP1Typedef SLdrLookAtOffset_MP1Typedef::MakeCopy(const SLdrLookAtOffset_MP1Typedef& from) {
  SLdrLookAtOffset_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
