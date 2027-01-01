// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrListItem.hpp"

SLdrListItem::SLdrListItem()
: x0_(rstl::string_l(""))
, x18_(0)
, x1c_(0) {}

SLdrListItem::~SLdrListItem() {}

void SLdrListItem::Load(SLdrListItem& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x02d82635:
      to.x0_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x9d57d098:
      to.x18_ = in.ReadInt32();
      break;
    case 0xf3046b43:
      to.x1c_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrListItem::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrListItem::DeepCopyTo(const SLdrListItem& from, SLdrListItem& to) {
  NScriptLoader::DeepCopy(from.x0_, to.x0_);
  to.x18_ = from.x18_;
  to.x1c_ = from.x1c_;
}

SLdrListItem SLdrListItem::MakeCopy(const SLdrListItem& from) {
  SLdrListItem copy;
  DeepCopyTo(from, copy);
  return copy;
}
