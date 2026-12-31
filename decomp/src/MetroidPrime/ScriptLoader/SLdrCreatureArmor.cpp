// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureArmor.hpp"

SLdrCreatureArmor::SLdrCreatureArmor()
: x8_(rstl::string_l(""))
, x98_(100) {}

SLdrCreatureArmor::~SLdrCreatureArmor() {}

void SLdrCreatureArmor::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureArmor::Load(SLdrCreatureArmor& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x910cad8c:
      to.x8_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xf3da116d:
      SLdrDamageVulnerability::Load(to.mDamageVulnerability, in, context);
      break;
    case 0x792505aa:
      to.x98_ = in.ReadInt32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureArmor::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf3da116d:
      size += SLdrDamageVulnerability::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureArmor::DeepCopyTo(const SLdrCreatureArmor& from, SLdrCreatureArmor& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  SLdrDamageVulnerability::DeepCopyTo(from.mDamageVulnerability, to.mDamageVulnerability);
  to.x98_ = from.x98_;
}

SLdrCreatureArmor SLdrCreatureArmor::MakeCopy(const SLdrCreatureArmor& from) {
  SLdrCreatureArmor copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureArmor);
