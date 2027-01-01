// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPlasmaProjectileMP1.hpp"

SLdrPlasmaProjectileMP1::SLdrPlasmaProjectileMP1()
: x8_(CObjectId::Invalid()) {}

SLdrPlasmaProjectileMP1::~SLdrPlasmaProjectileMP1() {}

void SLdrPlasmaProjectileMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPlasmaProjectileMP1::Load(SLdrPlasmaProjectileMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xece85d0c:
      to.x8_ = CObjectId(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPlasmaProjectileMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPlasmaProjectileMP1::DeepCopyTo(const SLdrPlasmaProjectileMP1& from, SLdrPlasmaProjectileMP1& to) {
  to.x8_ = from.x8_;
}

SLdrPlasmaProjectileMP1 SLdrPlasmaProjectileMP1::MakeCopy(const SLdrPlasmaProjectileMP1& from) {
  SLdrPlasmaProjectileMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPlasmaProjectileMP1);
