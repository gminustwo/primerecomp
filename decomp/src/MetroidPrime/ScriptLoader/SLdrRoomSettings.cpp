// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRoomSettings.hpp"

SLdrRoomSettings::SLdrRoomSettings() {}

SLdrRoomSettings::~SLdrRoomSettings() {}

void SLdrRoomSettings::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRoomSettings::Load(SLdrRoomSettings& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc028d01f:
      SLdrRoomRenderSettings::Load(to.mRoomRenderSettings, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRoomSettings::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc028d01f:
      size += SLdrRoomRenderSettings::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrRoomSettings::DeepCopyTo(const SLdrRoomSettings& from, SLdrRoomSettings& to) {
  SLdrRoomRenderSettings::DeepCopyTo(from.mRoomRenderSettings, to.mRoomRenderSettings);
}

SLdrRoomSettings SLdrRoomSettings::MakeCopy(const SLdrRoomSettings& from) {
  SLdrRoomSettings copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRoomSettings);
