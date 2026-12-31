// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRoomRenderSettings.hpp"

SLdrRoomRenderSettings::SLdrRoomRenderSettings()
: x0_(false) {}

SLdrRoomRenderSettings::~SLdrRoomRenderSettings() {}

void SLdrRoomRenderSettings::Load(SLdrRoomRenderSettings& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x71a12a41:
      to.x0_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRoomRenderSettings::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRoomRenderSettings::DeepCopyTo(const SLdrRoomRenderSettings& from, SLdrRoomRenderSettings& to) {
  to.x0_ = from.x0_;
}

SLdrRoomRenderSettings SLdrRoomRenderSettings::MakeCopy(const SLdrRoomRenderSettings& from) {
  SLdrRoomRenderSettings copy;
  DeepCopyTo(from, copy);
  return copy;
}
