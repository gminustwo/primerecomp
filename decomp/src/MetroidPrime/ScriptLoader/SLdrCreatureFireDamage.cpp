// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureFireDamage.hpp"

SLdrCreatureFireDamage::SLdrCreatureFireDamage()
: x80_(CDataEnumValue::Invalid())
, mBurnTime(0.0f) {}

SLdrCreatureFireDamage::~SLdrCreatureFireDamage() {}

void SLdrCreatureFireDamage::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureFireDamage::Load(SLdrCreatureFireDamage& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x83076721:
      SLdrElementalShotInfo::Load(to.mElementalShotInfo, in, context);
      break;
    case 0xb0085d6b:
      SLdrDamageOverTime::Load(to.mDamageOverTime, in, context);
      break;
    case 0x921ccc21:
      to.x80_ = CDataEnumValue(in);
      break;
    case 0xab5bb8b8:
      to.mBurnTime = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureFireDamage::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x83076721:
      size += SLdrElementalShotInfo::CalculateAllocatedMemorySize(in);
      break;
    case 0xb0085d6b:
      size += SLdrDamageOverTime::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureFireDamage::DeepCopyTo(const SLdrCreatureFireDamage& from, SLdrCreatureFireDamage& to) {
  SLdrElementalShotInfo::DeepCopyTo(from.mElementalShotInfo, to.mElementalShotInfo);
  SLdrDamageOverTime::DeepCopyTo(from.mDamageOverTime, to.mDamageOverTime);
  to.x80_ = from.x80_;
  to.mBurnTime = from.mBurnTime;
}

SLdrCreatureFireDamage SLdrCreatureFireDamage::MakeCopy(const SLdrCreatureFireDamage& from) {
  SLdrCreatureFireDamage copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureFireDamage);
