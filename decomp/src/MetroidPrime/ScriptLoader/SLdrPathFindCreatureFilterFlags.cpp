// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPathFindCreatureFilterFlags.hpp"

SLdrPathFindCreatureFilterFlags::SLdrPathFindCreatureFilterFlags()
: x0_(true)
, x1_(false)
, x2_(false)
, x3_(false)
, x4_(false)
, x5_(false)
, x6_(false)
, x7_(false) {}

SLdrPathFindCreatureFilterFlags::~SLdrPathFindCreatureFilterFlags() {}

void SLdrPathFindCreatureFilterFlags::Load(SLdrPathFindCreatureFilterFlags& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5739728a:
      to.x0_ = in.ReadBool();
      break;
    case 0x9db6267d:
      to.x1_ = in.ReadBool();
      break;
    case 0x415f20bd:
      to.x2_ = in.ReadBool();
      break;
    case 0x7eb43523:
      to.x3_ = in.ReadBool();
      break;
    case 0xbfc5c395:
      to.x4_ = in.ReadBool();
      break;
    case 0xee2b0daa:
      to.x5_ = in.ReadBool();
      break;
    case 0xf4fb2295:
      to.x6_ = in.ReadBool();
      break;
    case 0x346b12da:
      to.x7_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPathFindCreatureFilterFlags::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPathFindCreatureFilterFlags::DeepCopyTo(const SLdrPathFindCreatureFilterFlags& from, SLdrPathFindCreatureFilterFlags& to) {
  to.x0_ = from.x0_;
  to.x1_ = from.x1_;
  to.x2_ = from.x2_;
  to.x3_ = from.x3_;
  to.x4_ = from.x4_;
  to.x5_ = from.x5_;
  to.x6_ = from.x6_;
  to.x7_ = from.x7_;
}

SLdrPathFindCreatureFilterFlags SLdrPathFindCreatureFilterFlags::MakeCopy(const SLdrPathFindCreatureFilterFlags& from) {
  SLdrPathFindCreatureFilterFlags copy;
  DeepCopyTo(from, copy);
  return copy;
}
