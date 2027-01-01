// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTimeDilation.hpp"

SLdrTimeDilation::SLdrTimeDilation()
: x18_(false) {}

SLdrTimeDilation::~SLdrTimeDilation() {}

void SLdrTimeDilation::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrTimeDilation::Load(SLdrTimeDilation& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xddaa3d18:
      SLdrTimeDilationData::Load(to.mTimeDilationData, in, context);
      break;
    case 0xe609140b:
      to.x18_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTimeDilation::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xddaa3d18:
      size += SLdrTimeDilationData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTimeDilation::DeepCopyTo(const SLdrTimeDilation& from, SLdrTimeDilation& to) {
  SLdrTimeDilationData::DeepCopyTo(from.mTimeDilationData, to.mTimeDilationData);
  to.x18_ = from.x18_;
}

SLdrTimeDilation SLdrTimeDilation::MakeCopy(const SLdrTimeDilation& from) {
  SLdrTimeDilation copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrTimeDilation);
