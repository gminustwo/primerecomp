// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPickupGroup.hpp"

SLdrPickupGroup::SLdrPickupGroup()
: mGroup(CDataEnumValue::Invalid())
, mPickups() {}

SLdrPickupGroup::~SLdrPickupGroup() {}

void SLdrPickupGroup::Load(SLdrPickupGroup& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x666bc958:
      to.mGroup = CDataEnumValue(in);
      break;
    case 0xc7019dc5:
      to.mPickups.AssignFromStream(in, context.GetArena());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPickupGroup::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc7019dc5:
      size += CDataEnumBitField::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPickupGroup::DeepCopyTo(const SLdrPickupGroup& from, SLdrPickupGroup& to) {
  to.mGroup = from.mGroup;
  to.mPickups = from.mPickups;
}

SLdrPickupGroup SLdrPickupGroup::MakeCopy(const SLdrPickupGroup& from) {
  SLdrPickupGroup copy;
  DeepCopyTo(from, copy);
  return copy;
}
