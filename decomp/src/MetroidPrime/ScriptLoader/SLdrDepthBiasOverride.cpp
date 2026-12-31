// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDepthBiasOverride.hpp"

SLdrDepthBiasOverride::SLdrDepthBiasOverride()
: x0_(0) {}

SLdrDepthBiasOverride::~SLdrDepthBiasOverride() {}

void SLdrDepthBiasOverride::Load(SLdrDepthBiasOverride& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xbe93e7c3:
      to.x0_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDepthBiasOverride::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDepthBiasOverride::DeepCopyTo(const SLdrDepthBiasOverride& from, SLdrDepthBiasOverride& to) {
  to.x0_ = from.x0_;
}

SLdrDepthBiasOverride SLdrDepthBiasOverride::MakeCopy(const SLdrDepthBiasOverride& from) {
  SLdrDepthBiasOverride copy;
  DeepCopyTo(from, copy);
  return copy;
}
