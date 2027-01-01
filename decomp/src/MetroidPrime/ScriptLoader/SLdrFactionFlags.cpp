// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFactionFlags.hpp"

SLdrFactionFlags::SLdrFactionFlags()
: mFactions() {}

SLdrFactionFlags::~SLdrFactionFlags() {}

void SLdrFactionFlags::Load(SLdrFactionFlags& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1ea8677e:
      to.mFactions.AssignFromStream(in, context.GetArena());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFactionFlags::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1ea8677e:
      size += CDataEnumBitField::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrFactionFlags::DeepCopyTo(const SLdrFactionFlags& from, SLdrFactionFlags& to) {
  to.mFactions = from.mFactions;
}

SLdrFactionFlags SLdrFactionFlags::MakeCopy(const SLdrFactionFlags& from) {
  SLdrFactionFlags copy;
  DeepCopyTo(from, copy);
  return copy;
}
