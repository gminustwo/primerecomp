// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPickupSelector_InventoryCheck.hpp"

SLdrPickupSelector_InventoryCheck::SLdrPickupSelector_InventoryCheck()
: mProbability(0.6f) {}

SLdrPickupSelector_InventoryCheck::~SLdrPickupSelector_InventoryCheck() {}

ETypedefInterfaceType SLdrPickupSelector_InventoryCheck::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x27a1ca82); }

void SLdrPickupSelector_InventoryCheck::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrPickupSelector_InventoryCheck::Clone() const {
  rstl::ncrc_ptr< SLdrPickupSelector_InventoryCheck > copy = rstl::make_ncrc_ptr< SLdrPickupSelector_InventoryCheck >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrPickupSelector_InventoryCheck::Load(SLdrPickupSelector_InventoryCheck& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x670bd24b:
      NScriptLoader::LoadStructures(to.mGroups, in, context);
      break;
    case 0xeb913ef1:
      NScriptLoader::LoadStructures(to.mCounters, in, context);
      break;
    case 0x60261c3d:
      NScriptLoader::LoadStructures(to.mConditionChecks, in, context);
      break;
    case 0x698596a6:
      to.mProbability = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPickupSelector_InventoryCheck::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x670bd24b:
      NScriptLoader::AddListSize< SLdrPickupGroup >(size, in);
      break;
    case 0xeb913ef1:
      NScriptLoader::AddListSize< SLdrPickupCounter >(size, in);
      break;
    case 0x60261c3d:
      NScriptLoader::AddListSize< SLdrPickupConditionCheck >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPickupSelector_InventoryCheck::DeepCopyTo(const SLdrPickupSelector_InventoryCheck& from, SLdrPickupSelector_InventoryCheck& to) {
  NScriptLoader::DeepCopy(from.mGroups, to.mGroups);
  NScriptLoader::DeepCopy(from.mCounters, to.mCounters);
  NScriptLoader::DeepCopy(from.mConditionChecks, to.mConditionChecks);
  to.mProbability = from.mProbability;
}

SLdrPickupSelector_InventoryCheck SLdrPickupSelector_InventoryCheck::MakeCopy(const SLdrPickupSelector_InventoryCheck& from) {
  SLdrPickupSelector_InventoryCheck copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrPickupSelector_InventoryCheck);
