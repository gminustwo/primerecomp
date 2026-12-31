// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRenderWorld.hpp"

SLdrRenderWorld::SLdrRenderWorld()
: x8_(CObjectId::Invalid()) {}

SLdrRenderWorld::~SLdrRenderWorld() {}

void SLdrRenderWorld::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRenderWorld::Load(SLdrRenderWorld& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9339afee:
      to.x8_ = CObjectId(in);
      break;
    case 0x1a3bc4db:
      SLdrModelLightingData::Load(to.mModelLightingData, in, context);
      break;
    case 0xa1dce201:
      SLdrRenderWorldFlags::Load(to.mRenderWorldFlags, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRenderWorld::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1a3bc4db:
      size += SLdrModelLightingData::CalculateAllocatedMemorySize(in);
      break;
    case 0xa1dce201:
      size += SLdrRenderWorldFlags::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrRenderWorld::DeepCopyTo(const SLdrRenderWorld& from, SLdrRenderWorld& to) {
  to.x8_ = from.x8_;
  SLdrModelLightingData::DeepCopyTo(from.mModelLightingData, to.mModelLightingData);
  SLdrRenderWorldFlags::DeepCopyTo(from.mRenderWorldFlags, to.mRenderWorldFlags);
}

SLdrRenderWorld SLdrRenderWorld::MakeCopy(const SLdrRenderWorld& from) {
  SLdrRenderWorld copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRenderWorld);
