// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrWaterNormalMap.hpp"

SLdrWaterNormalMap::SLdrWaterNormalMap()
: x0_(CObjectId::Invalid())
, x18_(0.5f)
, x1c_(1.0f) {}

SLdrWaterNormalMap::~SLdrWaterNormalMap() {}

void SLdrWaterNormalMap::Load(SLdrWaterNormalMap& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x90a143ef:
      to.x0_ = CObjectId(in);
      break;
    case 0x138db2f0:
      SLdrWaterDirection::Load(to.mWaterDirection, in, context);
      break;
    case 0x522abd8a:
      to.x18_ = in.ReadReal32();
      break;
    case 0xd4483c7e:
      to.x1c_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrWaterNormalMap::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x138db2f0:
      size += SLdrWaterDirection::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrWaterNormalMap::DeepCopyTo(const SLdrWaterNormalMap& from, SLdrWaterNormalMap& to) {
  to.x0_ = from.x0_;
  SLdrWaterDirection::DeepCopyTo(from.mWaterDirection, to.mWaterDirection);
  to.x18_ = from.x18_;
  to.x1c_ = from.x1c_;
}

SLdrWaterNormalMap SLdrWaterNormalMap::MakeCopy(const SLdrWaterNormalMap& from) {
  SLdrWaterNormalMap copy;
  DeepCopyTo(from, copy);
  return copy;
}
