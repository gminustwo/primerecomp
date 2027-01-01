// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrControlCommandMappingSpline.hpp"

SLdrControlCommandMappingSpline::SLdrControlCommandMappingSpline()
: x40_(rstl::string_l("SplineRemapped")) {}

SLdrControlCommandMappingSpline::~SLdrControlCommandMappingSpline() {}

void SLdrControlCommandMappingSpline::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrControlCommandMappingSpline::Load(SLdrControlCommandMappingSpline& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x51f0e6a0:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x4fec19c2:
      to.x40_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrControlCommandMappingSpline::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x51f0e6a0:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrControlCommandMappingSpline::DeepCopyTo(const SLdrControlCommandMappingSpline& from, SLdrControlCommandMappingSpline& to) {
  to.mSpline = from.mSpline;
  NScriptLoader::DeepCopy(from.x40_, to.x40_);
}

SLdrControlCommandMappingSpline SLdrControlCommandMappingSpline::MakeCopy(const SLdrControlCommandMappingSpline& from) {
  SLdrControlCommandMappingSpline copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrControlCommandMappingSpline);
