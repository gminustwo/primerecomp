// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPathFindObstructionFlags.hpp"

SLdrPathFindObstructionFlags::SLdrPathFindObstructionFlags()
: x0_(false)
, x1_(false)
, x2_(false)
, x3_(false)
, x4_(false) {}

SLdrPathFindObstructionFlags::~SLdrPathFindObstructionFlags() {}

void SLdrPathFindObstructionFlags::Load(SLdrPathFindObstructionFlags& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xee681e52:
      to.x0_ = in.ReadBool();
      break;
    case 0x9baabb00:
      to.x1_ = in.ReadBool();
      break;
    case 0xae0199bb:
      to.x2_ = in.ReadBool();
      break;
    case 0x37843181:
      to.x3_ = in.ReadBool();
      break;
    case 0xdb93a23e:
      to.x4_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPathFindObstructionFlags::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPathFindObstructionFlags::DeepCopyTo(const SLdrPathFindObstructionFlags& from, SLdrPathFindObstructionFlags& to) {
  to.x0_ = from.x0_;
  to.x1_ = from.x1_;
  to.x2_ = from.x2_;
  to.x3_ = from.x3_;
  to.x4_ = from.x4_;
}

SLdrPathFindObstructionFlags SLdrPathFindObstructionFlags::MakeCopy(const SLdrPathFindObstructionFlags& from) {
  SLdrPathFindObstructionFlags copy;
  DeepCopyTo(from, copy);
  return copy;
}
