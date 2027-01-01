// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureRangedCombatBehavior.hpp"

SLdrCreatureRangedCombatBehavior::SLdrCreatureRangedCombatBehavior()
: x40_(1.5f)
, x44_(34.0f)
, x48_(3e+01f) {}

SLdrCreatureRangedCombatBehavior::~SLdrCreatureRangedCombatBehavior() {}

void SLdrCreatureRangedCombatBehavior::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureRangedCombatBehavior::Load(SLdrCreatureRangedCombatBehavior& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe37ff9d5:
      NScriptLoader::LoadTypedefs(to.x8_, in, context);
      break;
    case 0x7e3fbddd:
      to.x30_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x178e0d06:
      to.x40_ = in.ReadReal32();
      break;
    case 0x596c5022:
      to.x44_ = in.ReadReal32();
      break;
    case 0xd02afdd7:
      to.x48_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureRangedCombatBehavior::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe37ff9d5:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrICreatureAction > >(size, in);
      break;
    case 0x7e3fbddd:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureRangedCombatBehavior::DeepCopyTo(const SLdrCreatureRangedCombatBehavior& from, SLdrCreatureRangedCombatBehavior& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  NScriptLoader::DeepCopy(from.x30_, to.x30_);
  to.x40_ = from.x40_;
  to.x44_ = from.x44_;
  to.x48_ = from.x48_;
}

SLdrCreatureRangedCombatBehavior SLdrCreatureRangedCombatBehavior::MakeCopy(const SLdrCreatureRangedCombatBehavior& from) {
  SLdrCreatureRangedCombatBehavior copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureRangedCombatBehavior);
