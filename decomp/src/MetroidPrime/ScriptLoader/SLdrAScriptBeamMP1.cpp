// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAScriptBeamMP1.hpp"

SLdrAScriptBeamMP1::SLdrAScriptBeamMP1()
: mWeaponDescId(CObjectId::Invalid())
, xcc_(CObjectId::Invalid()) {}

SLdrAScriptBeamMP1::~SLdrAScriptBeamMP1() {}

void SLdrAScriptBeamMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAScriptBeamMP1::Load(SLdrAScriptBeamMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x20394817:
      to.mWeaponDescId = CObjectId(in);
      break;
    case 0x36cab89f:
      SLdrIntroBossAttack_MP1Typedef::Load(to.mBeamInfo, in, context);
      break;
    case 0x4312b9de:
      SLdrContactDamage_MP1Typedef::Load(to.mContactDamage, in, context);
      break;
    case 0x7725ae97:
      to.xcc_ = CObjectId(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAScriptBeamMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x36cab89f:
      size += SLdrIntroBossAttack_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x4312b9de:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAScriptBeamMP1::DeepCopyTo(const SLdrAScriptBeamMP1& from, SLdrAScriptBeamMP1& to) {
  to.mWeaponDescId = from.mWeaponDescId;
  SLdrIntroBossAttack_MP1Typedef::DeepCopyTo(from.mBeamInfo, to.mBeamInfo);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mContactDamage, to.mContactDamage);
  to.xcc_ = from.xcc_;
}

SLdrAScriptBeamMP1 SLdrAScriptBeamMP1::MakeCopy(const SLdrAScriptBeamMP1& from) {
  SLdrAScriptBeamMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAScriptBeamMP1);
