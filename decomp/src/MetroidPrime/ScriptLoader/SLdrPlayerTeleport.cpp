// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPlayerTeleport.hpp"

SLdrPlayerTeleport::SLdrPlayerTeleport()
: x1c_(0.5f)
, x20_(0.5f)
, x24_(true)
, x25_(true) {}

SLdrPlayerTeleport::~SLdrPlayerTeleport() {}

void SLdrPlayerTeleport::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPlayerTeleport::Load(SLdrPlayerTeleport& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xba05d269:
      SLdrPlayerRespawnData::Load(to.mPlayerRespawnData, in, context);
      break;
    case 0xb4e85b62:
      to.x1c_ = in.ReadReal32();
      break;
    case 0xaa1447f8:
      to.x20_ = in.ReadReal32();
      break;
    case 0x8d36af8b:
      to.x24_ = in.ReadBool();
      break;
    case 0xc7b1a312:
      to.x25_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPlayerTeleport::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xba05d269:
      size += SLdrPlayerRespawnData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPlayerTeleport::DeepCopyTo(const SLdrPlayerTeleport& from, SLdrPlayerTeleport& to) {
  SLdrPlayerRespawnData::DeepCopyTo(from.mPlayerRespawnData, to.mPlayerRespawnData);
  to.x1c_ = from.x1c_;
  to.x20_ = from.x20_;
  to.x24_ = from.x24_;
  to.x25_ = from.x25_;
}

SLdrPlayerTeleport SLdrPlayerTeleport::MakeCopy(const SLdrPlayerTeleport& from) {
  SLdrPlayerTeleport copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPlayerTeleport);
