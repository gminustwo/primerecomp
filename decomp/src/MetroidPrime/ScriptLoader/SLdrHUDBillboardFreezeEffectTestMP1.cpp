// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrHUDBillboardFreezeEffectTestMP1.hpp"

SLdrHUDBillboardFreezeEffectTestMP1::SLdrHUDBillboardFreezeEffectTestMP1()
: x8_(CObjectId::Invalid())
, x18_(CObjectId::Invalid())
, x28_(CObjectId::Invalid())
, x38_(CObjectId::Invalid()) {}

SLdrHUDBillboardFreezeEffectTestMP1::~SLdrHUDBillboardFreezeEffectTestMP1() {}

void SLdrHUDBillboardFreezeEffectTestMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrHUDBillboardFreezeEffectTestMP1::Load(SLdrHUDBillboardFreezeEffectTestMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xfbcc9d3e:
      to.x8_ = CObjectId(in);
      break;
    case 0xb3e0b026:
      to.x18_ = CObjectId(in);
      break;
    case 0x8467509d:
      to.x28_ = CObjectId(in);
      break;
    case 0x584f544c:
      to.x38_ = CObjectId(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrHUDBillboardFreezeEffectTestMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrHUDBillboardFreezeEffectTestMP1::DeepCopyTo(const SLdrHUDBillboardFreezeEffectTestMP1& from, SLdrHUDBillboardFreezeEffectTestMP1& to) {
  to.x8_ = from.x8_;
  to.x18_ = from.x18_;
  to.x28_ = from.x28_;
  to.x38_ = from.x38_;
}

SLdrHUDBillboardFreezeEffectTestMP1 SLdrHUDBillboardFreezeEffectTestMP1::MakeCopy(const SLdrHUDBillboardFreezeEffectTestMP1& from) {
  SLdrHUDBillboardFreezeEffectTestMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrHUDBillboardFreezeEffectTestMP1);
