// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFSMMessage.hpp"

SLdrFSMMessage::SLdrFSMMessage() {}

SLdrFSMMessage::~SLdrFSMMessage() {}

void SLdrFSMMessage::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrFSMMessage::Load(SLdrFSMMessage& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrFSMMessage::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrFSMMessage::DeepCopyTo(const SLdrFSMMessage& from, SLdrFSMMessage& to) {
}

SLdrFSMMessage SLdrFSMMessage::MakeCopy(const SLdrFSMMessage& from) {
  SLdrFSMMessage copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrFSMMessage);
