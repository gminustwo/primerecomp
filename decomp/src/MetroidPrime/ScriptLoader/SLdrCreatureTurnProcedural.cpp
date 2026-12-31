// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureTurnProcedural.hpp"

SLdrCreatureTurnProcedural::SLdrCreatureTurnProcedural()
: x10_(1e+01f)
, x14_(6e+01f) {}

SLdrCreatureTurnProcedural::~SLdrCreatureTurnProcedural() {}

void SLdrCreatureTurnProcedural::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureTurnProcedural::Load(SLdrCreatureTurnProcedural& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd59302f4:
      SLdrMinMaxDouble::Load(to.mMinMaxDouble, in, context);
      break;
    case 0x12fad544:
      to.x10_ = in.ReadReal32();
      break;
    case 0x501aeb75:
      to.x14_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureTurnProcedural::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd59302f4:
      size += SLdrMinMaxDouble::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureTurnProcedural::DeepCopyTo(const SLdrCreatureTurnProcedural& from, SLdrCreatureTurnProcedural& to) {
  SLdrMinMaxDouble::DeepCopyTo(from.mMinMaxDouble, to.mMinMaxDouble);
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
}

SLdrCreatureTurnProcedural SLdrCreatureTurnProcedural::MakeCopy(const SLdrCreatureTurnProcedural& from) {
  SLdrCreatureTurnProcedural copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureTurnProcedural);
