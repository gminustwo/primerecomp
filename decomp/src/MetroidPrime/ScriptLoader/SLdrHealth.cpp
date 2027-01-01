// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrHealth.hpp"

SLdrHealth::SLdrHealth()
: xa8_(0)
, xac_(false)
, xad_(false)
, xae_(false) {}

SLdrHealth::~SLdrHealth() {}

void SLdrHealth::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrHealth::Load(SLdrHealth& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1a7ac0b8:
      SLdrDamageVulnerability::Load(to.mDamageVulnerability, in, context);
      break;
    case 0x95baf969:
      NScriptLoader::LoadStructures(to.x80_, in, context);
      break;
    case 0x39cb61ed:
      to.xa8_ = in.ReadUint32();
      break;
    case 0xb94caebb:
      to.xac_ = in.ReadBool();
      break;
    case 0x680f7045:
      to.xad_ = in.ReadBool();
      break;
    case 0xbe064039:
      to.xae_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrHealth::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1a7ac0b8:
      size += SLdrDamageVulnerability::CalculateAllocatedMemorySize(in);
      break;
    case 0x95baf969:
      NScriptLoader::AddListSize< SLdrDamageVulnerabilityWithDataEnum >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrHealth::DeepCopyTo(const SLdrHealth& from, SLdrHealth& to) {
  SLdrDamageVulnerability::DeepCopyTo(from.mDamageVulnerability, to.mDamageVulnerability);
  NScriptLoader::DeepCopy(from.x80_, to.x80_);
  to.xa8_ = from.xa8_;
  to.xac_ = from.xac_;
  to.xad_ = from.xad_;
  to.xae_ = from.xae_;
}

SLdrHealth SLdrHealth::MakeCopy(const SLdrHealth& from) {
  SLdrHealth copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrHealth);
