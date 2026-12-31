// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrBossMeterState.hpp"

SLdrBossMeterState::SLdrBossMeterState()
: x8_(rstl::string_l("")) {}

SLdrBossMeterState::~SLdrBossMeterState() {}

void SLdrBossMeterState::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrBossMeterState::Load(SLdrBossMeterState& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa9652cd7:
      to.x8_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrBossMeterState::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrBossMeterState::DeepCopyTo(const SLdrBossMeterState& from, SLdrBossMeterState& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
}

SLdrBossMeterState SLdrBossMeterState::MakeCopy(const SLdrBossMeterState& from) {
  SLdrBossMeterState copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrBossMeterState);
