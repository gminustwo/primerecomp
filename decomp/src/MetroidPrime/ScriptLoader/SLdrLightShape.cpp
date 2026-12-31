// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLightShape.hpp"

SLdrLightShape::SLdrLightShape()
: x0_(CObjectId::Invalid()) {}

SLdrLightShape::~SLdrLightShape() {}

void SLdrLightShape::Load(SLdrLightShape& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x69602b8a:
      to.x0_ = CObjectId(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLightShape::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrLightShape::DeepCopyTo(const SLdrLightShape& from, SLdrLightShape& to) {
  to.x0_ = from.x0_;
}

SLdrLightShape SLdrLightShape::MakeCopy(const SLdrLightShape& from) {
  SLdrLightShape copy;
  DeepCopyTo(from, copy);
  return copy;
}
