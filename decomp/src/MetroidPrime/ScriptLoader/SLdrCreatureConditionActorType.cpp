// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionActorType.hpp"

SLdrCreatureConditionActorType::SLdrCreatureConditionActorType()
: mIncludeProjectiles(false)
, mIncludeProjectilesThatCannotBeEvaded(false) {}

SLdrCreatureConditionActorType::~SLdrCreatureConditionActorType() {}

ETypedefInterfaceType SLdrCreatureConditionActorType::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xa80fe573); }

void SLdrCreatureConditionActorType::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureConditionActorType::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureConditionActorType > copy = rstl::make_ncrc_ptr< SLdrCreatureConditionActorType >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureConditionActorType::Load(SLdrCreatureConditionActorType& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb3e05bbe:
      SLdrAiTargetType::Load(to.mAiTargetType, in, context);
      break;
    case 0xa68650c5:
      to.mIncludeProjectiles = in.ReadBool();
      break;
    case 0x6dee89fe:
      to.mIncludeProjectilesThatCannotBeEvaded = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureConditionActorType::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb3e05bbe:
      size += SLdrAiTargetType::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureConditionActorType::DeepCopyTo(const SLdrCreatureConditionActorType& from, SLdrCreatureConditionActorType& to) {
  SLdrAiTargetType::DeepCopyTo(from.mAiTargetType, to.mAiTargetType);
  to.mIncludeProjectiles = from.mIncludeProjectiles;
  to.mIncludeProjectilesThatCannotBeEvaded = from.mIncludeProjectilesThatCannotBeEvaded;
}

SLdrCreatureConditionActorType SLdrCreatureConditionActorType::MakeCopy(const SLdrCreatureConditionActorType& from) {
  SLdrCreatureConditionActorType copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureConditionActorType);
