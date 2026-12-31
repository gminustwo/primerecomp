// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPlayerStateChangeMP1.hpp"

SLdrPlayerStateChangeMP1::SLdrPlayerStateChangeMP1()
: mItemType(0)
, mItemCapacity(1)
, mItemCount(1)
, mControl(0)
, mControlCommandOption(0) {}

SLdrPlayerStateChangeMP1::~SLdrPlayerStateChangeMP1() {}

void SLdrPlayerStateChangeMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPlayerStateChangeMP1::Load(SLdrPlayerStateChangeMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe09b6833:
      to.mItemType = in.ReadInt32();
      break;
    case 0x5bf53de7:
      to.mItemCapacity = in.ReadInt32();
      break;
    case 0x765017f0:
      to.mItemCount = in.ReadInt32();
      break;
    case 0x683da5e7:
      to.mControl = in.ReadInt32();
      break;
    case 0x34bb0292:
      to.mControlCommandOption = in.ReadInt32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPlayerStateChangeMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPlayerStateChangeMP1::DeepCopyTo(const SLdrPlayerStateChangeMP1& from, SLdrPlayerStateChangeMP1& to) {
  to.mItemType = from.mItemType;
  to.mItemCapacity = from.mItemCapacity;
  to.mItemCount = from.mItemCount;
  to.mControl = from.mControl;
  to.mControlCommandOption = from.mControlCommandOption;
}

SLdrPlayerStateChangeMP1 SLdrPlayerStateChangeMP1::MakeCopy(const SLdrPlayerStateChangeMP1& from) {
  SLdrPlayerStateChangeMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPlayerStateChangeMP1);
