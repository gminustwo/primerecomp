// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureThunderDamage.hpp"

SLdrCreatureThunderDamage::SLdrCreatureThunderDamage()
: x80_(CDataEnumValue::Invalid())
, x84_(3.0f) {}

SLdrCreatureThunderDamage::~SLdrCreatureThunderDamage() {}

void SLdrCreatureThunderDamage::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureThunderDamage::Load(SLdrCreatureThunderDamage& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe0856b14:
      SLdrElementalShotInfo::Load(to.mElementalShotInfo, in, context);
      break;
    case 0x5ec3402c:
      SLdrDamageOverTime::Load(to.mDamageOverTime, in, context);
      break;
    case 0x0888a50b:
      to.x80_ = CDataEnumValue(in);
      break;
    case 0x95a9b81a:
      to.x84_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureThunderDamage::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe0856b14:
      size += SLdrElementalShotInfo::CalculateAllocatedMemorySize(in);
      break;
    case 0x5ec3402c:
      size += SLdrDamageOverTime::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureThunderDamage::DeepCopyTo(const SLdrCreatureThunderDamage& from, SLdrCreatureThunderDamage& to) {
  SLdrElementalShotInfo::DeepCopyTo(from.mElementalShotInfo, to.mElementalShotInfo);
  SLdrDamageOverTime::DeepCopyTo(from.mDamageOverTime, to.mDamageOverTime);
  to.x80_ = from.x80_;
  to.x84_ = from.x84_;
}

SLdrCreatureThunderDamage SLdrCreatureThunderDamage::MakeCopy(const SLdrCreatureThunderDamage& from) {
  SLdrCreatureThunderDamage copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureThunderDamage);
