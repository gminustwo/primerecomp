// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrStaticCollision.hpp"

SLdrStaticCollision::SLdrStaticCollision()
: x8_(CObjectId::Invalid()) {}

SLdrStaticCollision::~SLdrStaticCollision() {}

void SLdrStaticCollision::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrStaticCollision::Load(SLdrStaticCollision& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc6793af2:
      to.x8_ = CObjectId(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrStaticCollision::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrStaticCollision::DeepCopyTo(const SLdrStaticCollision& from, SLdrStaticCollision& to) {
  to.x8_ = from.x8_;
}

SLdrStaticCollision SLdrStaticCollision::MakeCopy(const SLdrStaticCollision& from) {
  SLdrStaticCollision copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrStaticCollision);
