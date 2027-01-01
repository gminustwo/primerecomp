// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTriggerProgressionVolume.hpp"

SLdrTriggerProgressionVolume::SLdrTriggerProgressionVolume()
: mTriggerProgressionType(ELdrTriggerProgressionType(0)) {}

SLdrTriggerProgressionVolume::~SLdrTriggerProgressionVolume() {}

void SLdrTriggerProgressionVolume::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrTriggerProgressionVolume::Load(SLdrTriggerProgressionVolume& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1625ded9:
      SLdrTriggerProgressionRadialData::Load(to.mTriggerProgressionRadialData, in, context);
      break;
    case 0x93109336:
      SLdrTriggerProgressionPhase::Load(to.mTriggerProgressionPhase, in, context);
      break;
    case 0xf9fc2236:
      to.mTriggerProgressionType = LdrToEnum_TriggerProgressionType(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTriggerProgressionVolume::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1625ded9:
      size += SLdrTriggerProgressionRadialData::CalculateAllocatedMemorySize(in);
      break;
    case 0x93109336:
      size += SLdrTriggerProgressionPhase::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTriggerProgressionVolume::DeepCopyTo(const SLdrTriggerProgressionVolume& from, SLdrTriggerProgressionVolume& to) {
  SLdrTriggerProgressionRadialData::DeepCopyTo(from.mTriggerProgressionRadialData, to.mTriggerProgressionRadialData);
  SLdrTriggerProgressionPhase::DeepCopyTo(from.mTriggerProgressionPhase, to.mTriggerProgressionPhase);
  to.mTriggerProgressionType = from.mTriggerProgressionType;
}

SLdrTriggerProgressionVolume SLdrTriggerProgressionVolume::MakeCopy(const SLdrTriggerProgressionVolume& from) {
  SLdrTriggerProgressionVolume copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrTriggerProgressionVolume);
