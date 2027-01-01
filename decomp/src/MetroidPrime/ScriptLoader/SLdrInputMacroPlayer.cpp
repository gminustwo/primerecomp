// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrInputMacroPlayer.hpp"

SLdrInputMacroPlayer::SLdrInputMacroPlayer()
: x8_(CObjectId::Invalid()) {}

SLdrInputMacroPlayer::~SLdrInputMacroPlayer() {}

void SLdrInputMacroPlayer::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrInputMacroPlayer::Load(SLdrInputMacroPlayer& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xcdd57187:
      to.x8_ = CObjectId(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrInputMacroPlayer::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrInputMacroPlayer::DeepCopyTo(const SLdrInputMacroPlayer& from, SLdrInputMacroPlayer& to) {
  to.x8_ = from.x8_;
}

SLdrInputMacroPlayer SLdrInputMacroPlayer::MakeCopy(const SLdrInputMacroPlayer& from) {
  SLdrInputMacroPlayer copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrInputMacroPlayer);
