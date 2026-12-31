// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRelayProbabilityGameMode.hpp"

SLdrRelayProbabilityGameMode::SLdrRelayProbabilityGameMode() {}

SLdrRelayProbabilityGameMode::~SLdrRelayProbabilityGameMode() {}

void SLdrRelayProbabilityGameMode::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRelayProbabilityGameMode::Load(SLdrRelayProbabilityGameMode& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5f595fe7:
      SLdrRelayProbabilityGameModeData::Load(to.mRelayProbabilityGameModeData, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRelayProbabilityGameMode::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5f595fe7:
      size += SLdrRelayProbabilityGameModeData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrRelayProbabilityGameMode::DeepCopyTo(const SLdrRelayProbabilityGameMode& from, SLdrRelayProbabilityGameMode& to) {
  SLdrRelayProbabilityGameModeData::DeepCopyTo(from.mRelayProbabilityGameModeData, to.mRelayProbabilityGameModeData);
}

SLdrRelayProbabilityGameMode SLdrRelayProbabilityGameMode::MakeCopy(const SLdrRelayProbabilityGameMode& from) {
  SLdrRelayProbabilityGameMode copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRelayProbabilityGameMode);
