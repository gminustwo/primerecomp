// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrProjectileLaunchData.hpp"

SLdrProjectileLaunchData::SLdrProjectileLaunchData() {}

SLdrProjectileLaunchData::~SLdrProjectileLaunchData() {}

void SLdrProjectileLaunchData::Load(SLdrProjectileLaunchData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8539aee1:
      SLdrExplosionData::Load(to.mExplosionData, in, context);
      break;
    case 0x8a2161c5:
      to.x38_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrProjectileLaunchData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8539aee1:
      size += SLdrExplosionData::CalculateAllocatedMemorySize(in);
      break;
    case 0x8a2161c5:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrProjectileLaunchData::DeepCopyTo(const SLdrProjectileLaunchData& from, SLdrProjectileLaunchData& to) {
  SLdrExplosionData::DeepCopyTo(from.mExplosionData, to.mExplosionData);
  NScriptLoader::DeepCopy(from.x38_, to.x38_);
}

SLdrProjectileLaunchData SLdrProjectileLaunchData::MakeCopy(const SLdrProjectileLaunchData& from) {
  SLdrProjectileLaunchData copy;
  DeepCopyTo(from, copy);
  return copy;
}
