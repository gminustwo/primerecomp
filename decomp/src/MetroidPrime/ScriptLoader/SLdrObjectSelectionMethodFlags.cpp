// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrObjectSelectionMethodFlags.hpp"

SLdrObjectSelectionMethodFlags::SLdrObjectSelectionMethodFlags()
: mCreatures(false)
, mOrbitTargets(false)
, mConnectedObjects(false)
, mRebuildConnectedObjects(false) {}

SLdrObjectSelectionMethodFlags::~SLdrObjectSelectionMethodFlags() {}

void SLdrObjectSelectionMethodFlags::Load(SLdrObjectSelectionMethodFlags& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xcccf5d16:
      to.mCreatures = in.ReadBool();
      break;
    case 0xfe16f83c:
      to.mOrbitTargets = in.ReadBool();
      break;
    case 0x10bc1e84:
      to.mConnectedObjects = in.ReadBool();
      break;
    case 0x8e37e69d:
      to.mRebuildConnectedObjects = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrObjectSelectionMethodFlags::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrObjectSelectionMethodFlags::DeepCopyTo(const SLdrObjectSelectionMethodFlags& from, SLdrObjectSelectionMethodFlags& to) {
  to.mCreatures = from.mCreatures;
  to.mOrbitTargets = from.mOrbitTargets;
  to.mConnectedObjects = from.mConnectedObjects;
  to.mRebuildConnectedObjects = from.mRebuildConnectedObjects;
}

SLdrObjectSelectionMethodFlags SLdrObjectSelectionMethodFlags::MakeCopy(const SLdrObjectSelectionMethodFlags& from) {
  SLdrObjectSelectionMethodFlags copy;
  DeepCopyTo(from, copy);
  return copy;
}
