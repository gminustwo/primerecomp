// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTrigger_MP1Typedef.hpp"

SLdrTrigger_MP1Typedef::SLdrTrigger_MP1Typedef()
: mFlags(1) {}

SLdrTrigger_MP1Typedef::~SLdrTrigger_MP1Typedef() {}

void SLdrTrigger_MP1Typedef::Load(SLdrTrigger_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x18706e5c:
      SLdrContactDamage_MP1Typedef::Load(to.mContactDamage, in, context);
      break;
    case 0x90c2ba20:
      SLdrVector_MP1Typedef::Load(to.mVector, in, context);
      break;
    case 0x0d18cf4a:
      to.mFlags = in.ReadInt32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTrigger_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x18706e5c:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x90c2ba20:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTrigger_MP1Typedef::DeepCopyTo(const SLdrTrigger_MP1Typedef& from, SLdrTrigger_MP1Typedef& to) {
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mContactDamage, to.mContactDamage);
  SLdrVector_MP1Typedef::DeepCopyTo(from.mVector, to.mVector);
  to.mFlags = from.mFlags;
}

SLdrTrigger_MP1Typedef SLdrTrigger_MP1Typedef::MakeCopy(const SLdrTrigger_MP1Typedef& from) {
  SLdrTrigger_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
