// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrNearbyEntityFlags.hpp"

SLdrNearbyEntityFlags::SLdrNearbyEntityFlags()
: mCreatures(false)
, mPlayer(false)
, mProjectiles(false) {}

SLdrNearbyEntityFlags::~SLdrNearbyEntityFlags() {}

void SLdrNearbyEntityFlags::Load(SLdrNearbyEntityFlags& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8e9a9c30:
      to.mCreatures = in.ReadBool();
      break;
    case 0x8cf26c66:
      to.mPlayer = in.ReadBool();
      break;
    case 0xfcd68c75:
      to.mProjectiles = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrNearbyEntityFlags::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrNearbyEntityFlags::DeepCopyTo(const SLdrNearbyEntityFlags& from, SLdrNearbyEntityFlags& to) {
  to.mCreatures = from.mCreatures;
  to.mPlayer = from.mPlayer;
  to.mProjectiles = from.mProjectiles;
}

SLdrNearbyEntityFlags SLdrNearbyEntityFlags::MakeCopy(const SLdrNearbyEntityFlags& from) {
  SLdrNearbyEntityFlags copy;
  DeepCopyTo(from, copy);
  return copy;
}
