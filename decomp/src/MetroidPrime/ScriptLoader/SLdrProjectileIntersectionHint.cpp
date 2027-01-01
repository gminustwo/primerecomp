// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrProjectileIntersectionHint.hpp"

SLdrProjectileIntersectionHint::SLdrProjectileIntersectionHint()
: x8_(CVector3f(0.0f, 1.5f, 0.0f)) {}

SLdrProjectileIntersectionHint::~SLdrProjectileIntersectionHint() {}

void SLdrProjectileIntersectionHint::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrProjectileIntersectionHint::Load(SLdrProjectileIntersectionHint& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xdadabbeb:
      to.x8_ = CVector3f(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrProjectileIntersectionHint::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrProjectileIntersectionHint::DeepCopyTo(const SLdrProjectileIntersectionHint& from, SLdrProjectileIntersectionHint& to) {
  to.x8_ = from.x8_;
}

SLdrProjectileIntersectionHint SLdrProjectileIntersectionHint::MakeCopy(const SLdrProjectileIntersectionHint& from) {
  SLdrProjectileIntersectionHint copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrProjectileIntersectionHint);
