// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureIceDamage.hpp"

SLdrCreatureIceDamage::SLdrCreatureIceDamage()
: x180_(3.0f)
, x184_(55.0f)
, x188_(25.0f)
, x18c_(25.0f) {}

SLdrCreatureIceDamage::~SLdrCreatureIceDamage() {}

void SLdrCreatureIceDamage::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureIceDamage::Load(SLdrCreatureIceDamage& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6b81f0ba:
      SLdrElementalShotInfo::Load(to.mElementalShotInfo, in, context);
      break;
    case 0x3427f6ec:
      SLdrDamageVulnerability::Load(to.mDamageVulnerability, in, context);
      break;
    case 0xee4e313d:
      to.x90_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x58e7c61c:
      SLdrDamageInfo::Load(to.mDamageInfo, in, context);
      break;
    case 0x946299e7:
      to.x180_ = in.ReadReal32();
      break;
    case 0x9588cea1:
      to.x184_ = in.ReadReal32();
      break;
    case 0x409fa30f:
      to.x188_ = in.ReadReal32();
      break;
    case 0x3c1c92f0:
      to.x18c_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureIceDamage::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6b81f0ba:
      size += SLdrElementalShotInfo::CalculateAllocatedMemorySize(in);
      break;
    case 0x3427f6ec:
      size += SLdrDamageVulnerability::CalculateAllocatedMemorySize(in);
      break;
    case 0xee4e313d:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0x58e7c61c:
      size += SLdrDamageInfo::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureIceDamage::DeepCopyTo(const SLdrCreatureIceDamage& from, SLdrCreatureIceDamage& to) {
  SLdrElementalShotInfo::DeepCopyTo(from.mElementalShotInfo, to.mElementalShotInfo);
  SLdrDamageVulnerability::DeepCopyTo(from.mDamageVulnerability, to.mDamageVulnerability);
  NScriptLoader::DeepCopy(from.x90_, to.x90_);
  SLdrDamageInfo::DeepCopyTo(from.mDamageInfo, to.mDamageInfo);
  to.x180_ = from.x180_;
  to.x184_ = from.x184_;
  to.x188_ = from.x188_;
  to.x18c_ = from.x18c_;
}

SLdrCreatureIceDamage SLdrCreatureIceDamage::MakeCopy(const SLdrCreatureIceDamage& from) {
  SLdrCreatureIceDamage copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureIceDamage);
