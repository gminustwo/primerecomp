// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCameraShaker.hpp"

SLdrCameraShaker::SLdrCameraShaker() {}

SLdrCameraShaker::~SLdrCameraShaker() {}

void SLdrCameraShaker::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCameraShaker::Load(SLdrCameraShaker& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf6048d5a:
      NScriptLoader::LoadStructures(to.x8_, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCameraShaker::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf6048d5a:
      NScriptLoader::AddListSize< SLdrCameraShakerData >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCameraShaker::DeepCopyTo(const SLdrCameraShaker& from, SLdrCameraShaker& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
}

SLdrCameraShaker SLdrCameraShaker::MakeCopy(const SLdrCameraShaker& from) {
  SLdrCameraShaker copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCameraShaker);
