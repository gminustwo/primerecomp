// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPickupGeneratorMP1.hpp"

SLdrPickupGeneratorMP1::SLdrPickupGeneratorMP1()
: mFrequency(0.0f) {}

SLdrPickupGeneratorMP1::~SLdrPickupGeneratorMP1() {}

void SLdrPickupGeneratorMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPickupGeneratorMP1::Load(SLdrPickupGeneratorMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2ed47586:
      SLdrVector_MP1Typedef::Load(to.mPosition, in, context);
      break;
    case 0xd742ab24:
      to.mFrequency = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPickupGeneratorMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2ed47586:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPickupGeneratorMP1::DeepCopyTo(const SLdrPickupGeneratorMP1& from, SLdrPickupGeneratorMP1& to) {
  SLdrVector_MP1Typedef::DeepCopyTo(from.mPosition, to.mPosition);
  to.mFrequency = from.mFrequency;
}

SLdrPickupGeneratorMP1 SLdrPickupGeneratorMP1::MakeCopy(const SLdrPickupGeneratorMP1& from) {
  SLdrPickupGeneratorMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPickupGeneratorMP1);
