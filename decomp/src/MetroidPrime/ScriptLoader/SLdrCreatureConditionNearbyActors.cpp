// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionNearbyActors.hpp"

SLdrCreatureConditionNearbyActors::SLdrCreatureConditionNearbyActors()
: mCreatureCondition_Participant(ELdrCreatureCondition_Participant(0))
, mMinCount(1) {}

SLdrCreatureConditionNearbyActors::~SLdrCreatureConditionNearbyActors() {}

ETypedefInterfaceType SLdrCreatureConditionNearbyActors::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xe763a808); }

void SLdrCreatureConditionNearbyActors::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureConditionNearbyActors::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureConditionNearbyActors > copy = rstl::make_ncrc_ptr< SLdrCreatureConditionNearbyActors >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureConditionNearbyActors::Load(SLdrCreatureConditionNearbyActors& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0e884fc5:
      SLdrNearbyEntityFlags::Load(to.mNearbyEntityFlags, in, context);
      break;
    case 0xb640fbe2:
      NScriptLoader::LoadTypedefs(to.mConditions, in, context);
      break;
    case 0x8b7596c0:
      to.mCreatureCondition_Participant = LdrToEnum_CreatureCondition_Participant(in);
      break;
    case 0xd9678cd1:
      to.mMinCount = in.ReadInt32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureConditionNearbyActors::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0e884fc5:
      size += SLdrNearbyEntityFlags::CalculateAllocatedMemorySize(in);
      break;
    case 0xb640fbe2:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrICreatureCondition > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureConditionNearbyActors::DeepCopyTo(const SLdrCreatureConditionNearbyActors& from, SLdrCreatureConditionNearbyActors& to) {
  SLdrNearbyEntityFlags::DeepCopyTo(from.mNearbyEntityFlags, to.mNearbyEntityFlags);
  NScriptLoader::DeepCopy(from.mConditions, to.mConditions);
  to.mCreatureCondition_Participant = from.mCreatureCondition_Participant;
  to.mMinCount = from.mMinCount;
}

SLdrCreatureConditionNearbyActors SLdrCreatureConditionNearbyActors::MakeCopy(const SLdrCreatureConditionNearbyActors& from) {
  SLdrCreatureConditionNearbyActors copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureConditionNearbyActors);
