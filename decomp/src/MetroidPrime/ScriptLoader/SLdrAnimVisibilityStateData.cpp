// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAnimVisibilityStateData.hpp"

SLdrAnimVisibilityStateData::SLdrAnimVisibilityStateData()
: x0_(rstl::string_l(""))
, x88_(rstl::string_l("")) {}

SLdrAnimVisibilityStateData::~SLdrAnimVisibilityStateData() {}

void SLdrAnimVisibilityStateData::Load(SLdrAnimVisibilityStateData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x29099040:
      to.x0_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x45bb99b9:
      SLdrExplosionData::Load(to.x18_, in, context);
      break;
    case 0xdb5f0b7c:
      SLdrExplosionData::Load(to.x50_, in, context);
      break;
    case 0x0820a641:
      to.x88_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAnimVisibilityStateData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x45bb99b9:
      size += SLdrExplosionData::CalculateAllocatedMemorySize(in);
      break;
    case 0xdb5f0b7c:
      size += SLdrExplosionData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAnimVisibilityStateData::DeepCopyTo(const SLdrAnimVisibilityStateData& from, SLdrAnimVisibilityStateData& to) {
  NScriptLoader::DeepCopy(from.x0_, to.x0_);
  SLdrExplosionData::DeepCopyTo(from.x18_, to.x18_);
  SLdrExplosionData::DeepCopyTo(from.x50_, to.x50_);
  NScriptLoader::DeepCopy(from.x88_, to.x88_);
}

SLdrAnimVisibilityStateData SLdrAnimVisibilityStateData::MakeCopy(const SLdrAnimVisibilityStateData& from) {
  SLdrAnimVisibilityStateData copy;
  DeepCopyTo(from, copy);
  return copy;
}
