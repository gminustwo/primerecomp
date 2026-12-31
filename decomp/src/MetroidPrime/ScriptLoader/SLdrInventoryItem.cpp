// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrInventoryItem.hpp"

SLdrInventoryItem::SLdrInventoryItem()
: x8_(CDataEnumValue::Invalid()) {}

SLdrInventoryItem::~SLdrInventoryItem() {}

void SLdrInventoryItem::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrInventoryItem::Load(SLdrInventoryItem& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x921813a9:
      to.x8_ = CDataEnumValue(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrInventoryItem::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrInventoryItem::DeepCopyTo(const SLdrInventoryItem& from, SLdrInventoryItem& to) {
  to.x8_ = from.x8_;
}

SLdrInventoryItem SLdrInventoryItem::MakeCopy(const SLdrInventoryItem& from) {
  SLdrInventoryItem copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrInventoryItem);
