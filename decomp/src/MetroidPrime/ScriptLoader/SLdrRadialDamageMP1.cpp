// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRadialDamageMP1.hpp"

SLdrRadialDamageMP1::SLdrRadialDamageMP1()
: mRadius(15.0f) {}

SLdrRadialDamageMP1::~SLdrRadialDamageMP1() {}

void SLdrRadialDamageMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRadialDamageMP1::Load(SLdrRadialDamageMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3d555d30:
      SLdrContactDamage_MP1Typedef::Load(to.mContactDamage, in, context);
      break;
    case 0x79398066:
      to.mRadius = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRadialDamageMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3d555d30:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrRadialDamageMP1::DeepCopyTo(const SLdrRadialDamageMP1& from, SLdrRadialDamageMP1& to) {
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mContactDamage, to.mContactDamage);
  to.mRadius = from.mRadius;
}

SLdrRadialDamageMP1 SLdrRadialDamageMP1::MakeCopy(const SLdrRadialDamageMP1& from) {
  SLdrRadialDamageMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRadialDamageMP1);
