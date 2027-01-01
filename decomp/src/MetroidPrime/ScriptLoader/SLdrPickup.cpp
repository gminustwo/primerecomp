// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPickup.hpp"

SLdrPickup::SLdrPickup()
: mPlayAcquiredEffects(ELdrPlayAcquiredEffects(1)) {}

SLdrPickup::~SLdrPickup() {}

void SLdrPickup::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPickup::Load(SLdrPickup& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa66bea89:
      SLdrPickupData::Load(to.mPickupData, in, context);
      break;
    case 0x0b3bfe27:
      to.xd0_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0xac03676f:
      SLdrPickupSpawnData::Load(to.mPickupSpawnData, in, context);
      break;
    case 0x71b4620f:
      to.mPlayAcquiredEffects = LdrToEnum_PlayAcquiredEffects(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPickup::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa66bea89:
      size += SLdrPickupData::CalculateAllocatedMemorySize(in);
      break;
    case 0x0b3bfe27:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0xac03676f:
      size += SLdrPickupSpawnData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPickup::DeepCopyTo(const SLdrPickup& from, SLdrPickup& to) {
  SLdrPickupData::DeepCopyTo(from.mPickupData, to.mPickupData);
  NScriptLoader::DeepCopy(from.xd0_, to.xd0_);
  SLdrPickupSpawnData::DeepCopyTo(from.mPickupSpawnData, to.mPickupSpawnData);
  to.mPlayAcquiredEffects = from.mPlayAcquiredEffects;
}

SLdrPickup SLdrPickup::MakeCopy(const SLdrPickup& from) {
  SLdrPickup copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPickup);
