// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrWindWaker.hpp"

SLdrWindWaker::SLdrWindWaker()
: x58_(false) {}

SLdrWindWaker::~SLdrWindWaker() {}

void SLdrWindWaker::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrWindWaker::Load(SLdrWindWaker& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc33ba8ab:
      SLdrGlobalWindData::Load(to.mGlobalWindData, in, context);
      break;
    case 0xde09700f:
      to.x58_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrWindWaker::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc33ba8ab:
      size += SLdrGlobalWindData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrWindWaker::DeepCopyTo(const SLdrWindWaker& from, SLdrWindWaker& to) {
  SLdrGlobalWindData::DeepCopyTo(from.mGlobalWindData, to.mGlobalWindData);
  to.x58_ = from.x58_;
}

SLdrWindWaker SLdrWindWaker::MakeCopy(const SLdrWindWaker& from) {
  SLdrWindWaker copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrWindWaker);
