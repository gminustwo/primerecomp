// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTerrainClutterDescription.hpp"

SLdrTerrainClutterDescription::SLdrTerrainClutterDescription()
: x0_(CObjectId::Invalid())
, x10_(1.0f)
, x14_(1.0f)
, x18_(1.0f) {}

SLdrTerrainClutterDescription::~SLdrTerrainClutterDescription() {}

void SLdrTerrainClutterDescription::Load(SLdrTerrainClutterDescription& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe2bca124:
      to.x0_ = CObjectId(in);
      break;
    case 0xd50d7e51:
      to.x10_ = in.ReadReal32();
      break;
    case 0x60ea6465:
      to.x14_ = in.ReadReal32();
      break;
    case 0xd5005185:
      to.x18_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTerrainClutterDescription::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTerrainClutterDescription::DeepCopyTo(const SLdrTerrainClutterDescription& from, SLdrTerrainClutterDescription& to) {
  to.x0_ = from.x0_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
  to.x18_ = from.x18_;
}

SLdrTerrainClutterDescription SLdrTerrainClutterDescription::MakeCopy(const SLdrTerrainClutterDescription& from) {
  SLdrTerrainClutterDescription copy;
  DeepCopyTo(from, copy);
  return copy;
}
