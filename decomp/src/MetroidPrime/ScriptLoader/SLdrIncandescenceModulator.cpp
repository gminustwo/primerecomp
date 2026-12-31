// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrIncandescenceModulator.hpp"

SLdrIncandescenceModulator::SLdrIncandescenceModulator() {}

SLdrIncandescenceModulator::~SLdrIncandescenceModulator() {}

void SLdrIncandescenceModulator::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrIncandescenceModulator::Load(SLdrIncandescenceModulator& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7641499e:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrIncandescenceModulator::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7641499e:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrIncandescenceModulator::DeepCopyTo(const SLdrIncandescenceModulator& from, SLdrIncandescenceModulator& to) {
  to.mSpline = from.mSpline;
}

SLdrIncandescenceModulator SLdrIncandescenceModulator::MakeCopy(const SLdrIncandescenceModulator& from) {
  SLdrIncandescenceModulator copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrIncandescenceModulator);
