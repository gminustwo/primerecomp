// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrExplosion.hpp"

SLdrExplosion::SLdrExplosion() {}

SLdrExplosion::~SLdrExplosion() {}

void SLdrExplosion::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrExplosion::Load(SLdrExplosion& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1745c038:
      SLdrExplosionData::Load(to.mExplosionData, in, context);
      break;
    case 0x3b1ceb0a:
      SLdrModelLightingData::Load(to.mModelLightingData, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrExplosion::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1745c038:
      size += SLdrExplosionData::CalculateAllocatedMemorySize(in);
      break;
    case 0x3b1ceb0a:
      size += SLdrModelLightingData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrExplosion::DeepCopyTo(const SLdrExplosion& from, SLdrExplosion& to) {
  SLdrExplosionData::DeepCopyTo(from.mExplosionData, to.mExplosionData);
  SLdrModelLightingData::DeepCopyTo(from.mModelLightingData, to.mModelLightingData);
}

SLdrExplosion SLdrExplosion::MakeCopy(const SLdrExplosion& from) {
  SLdrExplosion copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrExplosion);
