// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrEnvFxLooseData.hpp"

SLdrEnvFxLooseData::SLdrEnvFxLooseData() {}

SLdrEnvFxLooseData::~SLdrEnvFxLooseData() {}

void SLdrEnvFxLooseData::Load(SLdrEnvFxLooseData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x900d6d5e:
      SLdrEnvFxRainLooseData::Load(to.mEnvFxRainLooseData, in, context);
      break;
    case 0xd2eb858b:
      SLdrEnvFxSnowLooseData::Load(to.mEnvFxSnowLooseData, in, context);
      break;
    case 0xec023b18:
      SLdrEnvFxUnderwaterLooseData::Load(to.mEnvFxUnderwaterLooseData, in, context);
      break;
    case 0x4cb9b0d3:
      SLdrEnvFxCommonData::Load(to.mEnvFxCommonData, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrEnvFxLooseData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x900d6d5e:
      size += SLdrEnvFxRainLooseData::CalculateAllocatedMemorySize(in);
      break;
    case 0xd2eb858b:
      size += SLdrEnvFxSnowLooseData::CalculateAllocatedMemorySize(in);
      break;
    case 0xec023b18:
      size += SLdrEnvFxUnderwaterLooseData::CalculateAllocatedMemorySize(in);
      break;
    case 0x4cb9b0d3:
      size += SLdrEnvFxCommonData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrEnvFxLooseData::DeepCopyTo(const SLdrEnvFxLooseData& from, SLdrEnvFxLooseData& to) {
  SLdrEnvFxRainLooseData::DeepCopyTo(from.mEnvFxRainLooseData, to.mEnvFxRainLooseData);
  SLdrEnvFxSnowLooseData::DeepCopyTo(from.mEnvFxSnowLooseData, to.mEnvFxSnowLooseData);
  SLdrEnvFxUnderwaterLooseData::DeepCopyTo(from.mEnvFxUnderwaterLooseData, to.mEnvFxUnderwaterLooseData);
  SLdrEnvFxCommonData::DeepCopyTo(from.mEnvFxCommonData, to.mEnvFxCommonData);
}

SLdrEnvFxLooseData SLdrEnvFxLooseData::MakeCopy(const SLdrEnvFxLooseData& from) {
  SLdrEnvFxLooseData copy;
  DeepCopyTo(from, copy);
  return copy;
}
